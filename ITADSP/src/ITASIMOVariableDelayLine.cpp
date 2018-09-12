#include <ITASIMOVariableDelayLine.h>

#include <ITAFastMath.h>
#include <ITANumericUtils.h>
#include <ITASampleBuffer.h>
#include <ITASampleFrame.h>
#include <ITAInterpolation.h>

#include <spline.h>

#include <cassert>
#include <cmath>

// Interpolation resampling factor range (otherwise crossfading is used)
#define MIN_RESAMPLING_FACTOR 0.0f // [0, inf) ... aber sinnvoll z.B. 0, 0.1, 0.5 (< 1)
#define MAX_RESAMPLING_FACTOR 2.5f // [0, inf) ... aber sinnvoll z.B. 1, 1.5, 2, 3 (> 1)


CITASIMOVariableDelayLine::CITASIMOVariableDelayLine( const double dSamplerate, const int iBlocklength, const float fReservedMaxDelaySamples, const int iAlgorithm )
	: m_dSampleRate( dSamplerate ),
	m_iBlockLength( iBlocklength ),
	m_iSwitchingAlgorithm( iAlgorithm ),
	m_psbVDLBuffer( nullptr ),
	m_psbTemp( nullptr ),
	m_pInterpolationRoutine( nullptr ),
	m_bBenchmark( false )
{
	assert( dSamplerate > 0 );
	assert( iBlocklength > 0 );

	// Define size of temp buffer depending on maximum oversampling factor
	int iTempBufferBlockLength = ( ( int ) ceil( MAX_RESAMPLING_FACTOR ) + 1 )*m_iBlockLength;
	m_psbTemp = new ITASampleBuffer( iTempBufferBlockLength, true );

	ReserveMaximumDelaySamples( fReservedMaxDelaySamples );

	m_iFadeLength = std::min( m_iBlockLength, 32 );

	if( m_iSwitchingAlgorithm == LINEAR_INTERPOLATION )
		m_pInterpolationRoutine = new CITASampleLinearInterpolation();

	if( m_iSwitchingAlgorithm == CUBIC_SPLINE_INTERPOLATION )
		m_pInterpolationRoutine = new CITASampleCubicSplineInterpolation();

	if( m_iSwitchingAlgorithm == WINDOWED_SINC_INTERPOLATION )
		m_pInterpolationRoutine = new CITASampleWindowedSincInterpolation();

	Clear();
}

void CITASIMOVariableDelayLine::Clear()
{
	m_psbVDLBuffer->Zero(); // Very important, because on small delays the potentially unititialized end of VDL is also read
	m_psbTemp->Zero();

	m_iWriteCursor = 0;
	m_lUserCursors.clear();
	m_bStarted = false;

	m_swProcess.reset();
}

CITASIMOVariableDelayLine::~CITASIMOVariableDelayLine()
{
	delete m_psbVDLBuffer;
	delete m_psbTemp;
	delete m_pInterpolationRoutine;
}

int CITASIMOVariableDelayLine::GetAlgorithm() const
{
	return m_iSwitchingAlgorithm;
}

void CITASIMOVariableDelayLine::SetAlgorithm( int iAlgorithm )
{
	m_iSwitchingAlgorithm = iAlgorithm;
}

float CITASIMOVariableDelayLine::GetReservedMaximumDelaySamples() const
{
	return ( float ) ( m_iVDLBufferSize - m_iBlockLength );
}

float CITASIMOVariableDelayLine::GetReservedMaximumDelayTime() const
{
	return GetReservedMaximumDelaySamples() / ( float ) m_dSampleRate;
}

int CITASIMOVariableDelayLine::GetMinimumDelaySamples() const
{
	if( !m_pInterpolationRoutine )
		return 0;

	int iLeft, iRight;
	m_pInterpolationRoutine->GetOverlapSamples( iLeft, iRight );

	return ( iLeft + iRight );
}

float CITASIMOVariableDelayLine::GetMinimumDelayTime() const
{
	return GetMinimumDelaySamples() / ( float ) m_dSampleRate;
}

void CITASIMOVariableDelayLine::ReserveMaximumDelaySamples( float fMaxDelaySamples )
{
	// Festlegung: Die Methode darf nicht parallel betreten werden (non-reentrant)

	assert( fMaxDelaySamples >= 0 ); // Verzögerung immer positiv

	// Anzahl Pufferblöcke bestimmen
	int iNewBufferSize = uprmul( ( int ) ceil( fMaxDelaySamples ), m_iBlockLength );

	assert( iNewBufferSize > 0 ); // Puffer muss eine Größe haben

	if( !m_psbVDLBuffer )
	{

		/*
		 *  Erste Initalisierung des Puffers
		 *  Hinweis: Hier ist keine Synchronisierung erforderlich, da dieser Ast
		 *  nur durch den Konstruktor aufgerufen wird
		 */

		m_psbVDLBuffer = new ITASampleBuffer( iNewBufferSize, true ); // Important! set all samples to zero.
		m_iVDLBufferSize = iNewBufferSize;
		m_iWriteCursor = 0;

	}
	else
	{

		// Puffer schon gross genug => Nichts tun...
		if( m_psbVDLBuffer->length() >= iNewBufferSize ) return;

		assert( m_psbVDLBuffer->length() >= 0 ); // VDL-Pufferlänge muss eine Größe haben

		m_csBuffer.enter();


		// Alte Puffergröße sichern
		int iOldBufferSize = m_psbVDLBuffer->length();

		// Vorhandene Daten zyklisch Kopieren (aktuelle Schreibposition => Anfang abrollen)
		ITASampleBuffer* psbNewBuffer = new ITASampleBuffer( iNewBufferSize, true ); // Important! set all samples to zero.
		psbNewBuffer->cyclic_write( m_psbVDLBuffer, iNewBufferSize, m_iWriteCursor, 0 );

		// Alten Puffer freigeben, neuen zuweisen
		delete m_psbVDLBuffer;
		m_psbVDLBuffer = psbNewBuffer;
		m_iVDLBufferSize = iNewBufferSize;
		m_iWriteCursor = iOldBufferSize; // Hinten anhängend weiterschreiben

		m_csBuffer.leave();
	}
}

void CITASIMOVariableDelayLine::ReserveMaximumDelayTime( const float fMaxDelaySecs )
{
	ReserveMaximumDelaySamples( fMaxDelaySecs * ( float ) m_dSampleRate );
}

int CITASIMOVariableDelayLine::AddCursor()
{
	int iMaxNumber = -1;
	std::vector< int > vrIDs = GetCursorIDs();
	for( size_t i = 0; i < vrIDs.size(); i++ )
		if( iMaxNumber < vrIDs[ i ] )
			iMaxNumber = vrIDs[ i ];

	const int iID = iMaxNumber + 1;
	m_lUserCursors[ iID ] = CITAVDLReadCursor();
	
	return iID;
}

bool CITASIMOVariableDelayLine::CursorExists( const int iCursorID ) const
{
	std::map< int, CITAVDLReadCursor >::const_iterator cit = m_lUserCursors.find( iCursorID );
	return ( cit != m_lUserCursors.end() );
}

std::vector< int > CITASIMOVariableDelayLine::GetCursorIDs() const
{
	std::vector< int > viCursorIDs;
	std::map< int, CITAVDLReadCursor >::const_iterator cit = m_lUserCursors.begin();
	while( cit != m_lUserCursors.end() )
		viCursorIDs.push_back( cit++->first );

	return viCursorIDs;
}

int CITASIMOVariableDelayLine::GetNumCursors() const
{
	return int( m_lUserCursors.size() );
}

float CITASIMOVariableDelayLine::GetCurrentDelaySamples( const int iCursorID ) const
{
	if( !CursorExists( iCursorID ) )
		ITA_EXCEPT1( INVALID_PARAMETER, "Could not find requested read cursor" );

	// Um Konsistenz zu wahren geben wir immer den
	// neuen Verzögerungswert zurück, da es sein kann,
	// dass Getter und Setter für den Delay mehrmals benutzt werden,
	// ohne dass im Process() Schritt der neue Wert als Aktueller
	// übernommen wurde.

	std::map< int, CITAVDLReadCursor >::const_iterator cit = m_lUserCursors.find( iCursorID );
	const CITAVDLReadCursor& oReadCursor( cit->second );

	return oReadCursor.fNewReadCursorSamples;
}

void CITASIMOVariableDelayLine::SetDelaySamples( const int iID, const float fDelaySamples )
{
	assert( fDelaySamples >= 0 ); // Verzögerung immer positiv

	// Internen Puffer vergrößern
	/* Erfordert die neuen Verzögerung auch eine Puffer-Vergrößerung,
	 * ist es wahrscheinlich, dass bald erneut eine Vergrößerung nötig ist.
	 * Dies ist teuer, deshalb erzwingen wird hier direkt eine deutliche
	 * Vergrößerung.
	 */
	if( m_iVDLBufferSize - m_iBlockLength < ceil( fDelaySamples ) )
		ReserveMaximumDelaySamples( ceil( fDelaySamples ) * 2 );

	if( !CursorExists( iID ) )
		ITA_EXCEPT1( INVALID_PARAMETER, "Could not find requested read cursor" );

	CITAVDLReadCursor& oReadCursor( m_lUserCursors[ iID ] );
	oReadCursor.fNewReadCursorSamples = fDelaySamples;

	// If not started, set both to avoid artifact on first block
	if( !m_bStarted )
		oReadCursor.fOldReadCursorSamples = fDelaySamples;
}

void CITASIMOVariableDelayLine::SetDelayTime( const int iCursorID, const float fDelaySeconds )
{
	SetDelaySamples( iCursorID, fDelaySeconds * ( float ) m_dSampleRate );
}

void CITASIMOVariableDelayLine::WriteBlock( const ITASampleBuffer* psbInput )
{
	if( !m_bStarted )
		m_bStarted = true;

	assert( m_iWriteCursor % m_iBlockLength == 0 );
	m_psbVDLBuffer->write( psbInput, m_iBlockLength, 0, m_iWriteCursor );
}

void CITASIMOVariableDelayLine::ReadBlockAndIncrement( ITASampleFrame* psfOutput )
{
	assert( psfOutput );
	const std::vector< int > viIDs = GetCursorIDs();

	if( psfOutput->GetNumChannels() != GetNumCursors() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Mismatching channel number, provide a sample frame with same number of channels as cursors available" );

	for( int i = 0; i < GetNumCursors(); i++ )
		ReadBlock( viIDs[ i ], &( *psfOutput )[ i ] );

	Increment();
}

void CITASIMOVariableDelayLine::ReadBlock( const int iCursorID, ITASampleBuffer* psbOutput )
{
	if( !CursorExists( iCursorID ) )
		ITA_EXCEPT1( INVALID_PARAMETER, "Could not find requested read cursor" );

	m_swProcess.start();

	int iAlgorithmLocalCopy = m_iSwitchingAlgorithm;

	float fCurrentDelayLocalCopy = m_lUserCursors[ iCursorID ].fOldReadCursorSamples;
	float fNewDelayLocalCopy = m_lUserCursors[ iCursorID ].fNewReadCursorSamples;
	
	// Use a fast-forward copy in case of no new delay (static situation)
	if( fNewDelayLocalCopy == fCurrentDelayLocalCopy )
	{
		// No change of delay, simply copy samples from read cursor
		int iReadCursor = ( m_iWriteCursor - ( int ) ceil( fCurrentDelayLocalCopy ) + m_iVDLBufferSize ) % m_iVDLBufferSize;
		psbOutput->cyclic_write( m_psbVDLBuffer, m_iBlockLength, iReadCursor, 0 );

		return;
	}


	// --= Änderung der Verzögerung =--

	// Zerlegen in Ganzzahl und Kommazahl
	int iCurrentIntDelay = ( int ) ceil( fCurrentDelayLocalCopy );
	float fCurrentFracDelay = ( float ) iCurrentIntDelay - fCurrentDelayLocalCopy;
	assert( fCurrentFracDelay >= 0.0f );  // Subsample darf nicht negativ sein
	int iNewIntDelay = ( int ) ceil( fNewDelayLocalCopy );
	float fNewFracDelay = ( float ) iNewIntDelay - fNewDelayLocalCopy;
	assert( fNewFracDelay >= 0.0f ); // Subsample darf nicht negativ sein
	int iDeltaDelay = iNewIntDelay - iCurrentIntDelay;

	// Falls Interpolation gewünscht ist, Grenzen prüfen
	if( ( iAlgorithmLocalCopy == LINEAR_INTERPOLATION ) ||
		( iAlgorithmLocalCopy == WINDOWED_SINC_INTERPOLATION ) ||
		( iAlgorithmLocalCopy == CUBIC_SPLINE_INTERPOLATION ) )
	{

		/*
		 * Folgendes Problem kann bei der Abstandsverkleinerung auftreten:
		 * Ist die Abstandsverkleinerung zu schnell, werden Frequenzen so stark gestaucht,
		 * dass sie über die Nyquist-Grenze der Soundkarte hinaus wandern (22.05 kHz) und
		 * bei der Abtastung zu Alias-Fehlern führen. Es muss hierfür das Eingangssignal
		 * entsprechend tiefpass gefiltert werden. Eine synchrone Abtastratenerhöhung
		 * kann auch sinnvoll sein. Diese muss nach der Interpolation erneut tp-gefiltert
		 * und entsprechend runtergesetzt werden.
		 *
		 * Folgendes Problem kann bei der Abstandsvergrößerung auftreten:
		 * Ist die Abstandsvergrößerung sehr schnell, werden im Grenzfall lediglich
		 * einige Stützsamples zur Interpolation vieler Ausgangssamples genutzt,
		 * aber ein systembedingte Grenze existiert bis zur Schallgeschwindigkeit
		 * nicht.
		 *
		 * Kann die Interpolation die entsprechenden Frequenzen nicht nachbilden,
		 * treten Verzerrungen auf, bei der Linearinterpolation nicht-lineare Ver-
		 * zerrungen. Diese Fehler Verstärken sich zunehmend.
		 *
		 */

		// Resamplingfaktor auf dem Eingangsstream bezogen auf eine Blocklänge berechnen
		float fResamplingFactor = 1 - iDeltaDelay / ( float ) m_iBlockLength;

		// Wenn Voraussetzungen verletzt werden, für diesen Bearbeitungsschritt auf weiches Umschalten wechseln
		if( ( fResamplingFactor <= MIN_RESAMPLING_FACTOR ) || ( fResamplingFactor > MAX_RESAMPLING_FACTOR ) )
		{
			iAlgorithmLocalCopy = CROSSFADE;
		}
	}


	// --= Leseköpfe =--

	// VDL-Puffergröße wird nur addiert, damit
	int iReadCursorCurrent = ( m_iWriteCursor - iCurrentIntDelay + m_iVDLBufferSize ) % m_iVDLBufferSize;
	int iReadCursorNew = ( m_iWriteCursor - iNewIntDelay + m_iVDLBufferSize ) % m_iVDLBufferSize;
	assert( iReadCursorCurrent >= 0 ); // Cursor darf nicht negativ sein
	assert( iReadCursorNew >= 0 ); // Cursor darf nicht negativ sein


	// --= Umschaltverfahren =--
	
	int iSize;
	int iLeft, iRight; // Überlappung an den Grenzen
	switch( iAlgorithmLocalCopy )
	{

		// o Hartes Umschalten
	case SWITCH:
	{
		// Direkt neue Verzögerung nehmen. Einfach kopieren. Keine Rücksicht nehmen.
		psbOutput->cyclic_write( m_psbVDLBuffer, m_iBlockLength, iReadCursorNew, 0 );

		break;
	}

		// o Umschalten mittels Kreuzblende
	case CROSSFADE:
	{
		// Kreuzblende mittels temporärem Puffer
		assert( m_iFadeLength <= m_psbTemp->length() ); // Zu große Blende für diesen Puffer
		m_psbTemp->cyclic_write( m_psbVDLBuffer, m_iFadeLength, iReadCursorCurrent, 0 );
		psbOutput->cyclic_write( m_psbVDLBuffer, m_iBlockLength, iReadCursorNew, 0 );

		psbOutput->Crossfade( m_psbTemp, 0, m_iFadeLength, ITABase::CrossfadeDirection::FROM_SOURCE, ITABase::FadingFunction::COSINE_SQUARE );

		break;
	}

		// o Umschalten durch Stauchen oder Strecken: Lineare Interpolation, Kubische Spline-Interpolation oder gefensterte Sinc-Interpolation
	default:
	{
		/* Zur Erklärung:

			Verringerung der Verzögerung => Samples stauchen
			(Size > Blocklength), "Zeit" muss eingeholt werden
			Resamplingfaktor > 1

			Vergrößern der Verzögerung => Samples strecken
			(Size < Blocklength), "Zeit" muss gedehnt werden
			Resamplingfaktor < 1
			*/

		// Überlappung an den Grenzen holen
		m_pInterpolationRoutine->GetOverlapSamples( iLeft, iRight );

		// Neuer Abstand
		if( iNewIntDelay < iLeft )
			iSize = m_iBlockLength; // Kausalität erzwingen, wenn der Abstand kleiner als linker Überlappbereich ist
		else
			iSize = iCurrentIntDelay - iNewIntDelay + m_iBlockLength;

		// Sicherstellen, dass Daten des rechten Überlappungsbereichs vorhanden sind
		// (VDL Puffer sollte immer mindestens eine Blocklänge größer sein als die
		//  aktuelle Verzögerung)
		assert( iLeft < m_iBlockLength ); // Überlapp links bereits größer als Blocklänge
		assert( iRight < m_iBlockLength ); // Überlapp rechts bereits größer als Blocklänge
		assert( m_iVDLBufferSize > iNewIntDelay + iRight ); // Neue Verzögerung und rechter Überlapp größer als VDL Länge

		// "Size" Daten plus Überlappung aus dem Hauptpuffer vom momentanen Lesekopf an
		// den Anfang des Temporärpuffers kopieren
		assert( iLeft + iSize + iRight <= m_psbTemp->length() ); // iTempBufferBlockLength zu klein
		m_psbTemp->cyclic_write( m_psbVDLBuffer, iLeft + iSize + iRight, iReadCursorCurrent - iLeft, 0 );

		// Interpolieren: Temporärpuffer (Größe Size+Offset) --> Output (Größe Blocklänge)
		// Input Offset = iLeft -> effektive Inputlänge = iSize
		// iRight wird implizit durch die Interpolationsroutine verwendet, d.h.
		// bei iInputLength von iLeft+iSize wird auf weitere Daten zugegriffen, die 
		// rechts davon liegen und im Temporärpuffer vorhanden sein müssen!
		int iInputLength = iLeft + iSize;
		int iInputStartOffset = iLeft;
		m_pInterpolationRoutine->Interpolate( m_psbTemp, iInputLength, iInputStartOffset, psbOutput, m_iBlockLength );

		break;
	}

	} // end case switch

	// Neue Verzögerung speichern
	m_lUserCursors[ iCursorID ].fOldReadCursorSamples = fNewDelayLocalCopy;
	
	// Zeitnahme
	double t = m_swProcess.stop();

	if( m_bBenchmark && t > double( m_iBlockLength ) / m_dSampleRate )
		std::cerr << "[ SIMOVDL ] Stream processing panic, reading block for cursor " << iCursorID << " took too long: " << t << std::endl;

	return;
}

void CITASIMOVariableDelayLine::Increment()
{
	// Increment write cursor by one block (BlockPointerIncrement)
	m_iWriteCursor = ( m_iWriteCursor + m_iBlockLength ) % m_iVDLBufferSize;
}
