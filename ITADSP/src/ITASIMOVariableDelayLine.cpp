#include "ITASIMOVariableDelayLine.h"

#include <ITAFastMath.h>
#include <ITANumericUtils.h>
#include <ITASampleBuffer.h>

#include <spline.h>

#include <cassert>
#include <cmath>
#include "ITAConstants.h"

// Interpolation resampling factor range (otherwise crossfading is used)
#define MIN_RESAMPLING_FACTOR 0.0f // [0, inf) ... aber sinnvoll z.B. 0, 0.1, 0.5 (< 1)
#define MAX_RESAMPLING_FACTOR 2.5f // [0, inf) ... aber sinnvoll z.B. 1, 1.5, 2, 3 (> 1)


CITASIMOVariableDelayLine::CITASIMOVariableDelayLine( const double dSamplerate, const int iBlocklength, const float fReservedMaxDelaySamples, const int iAlgorithm )
	: m_dSampleRate( dSamplerate ),
	m_iBlockLength( iBlocklength ),
	m_iSwitchingAlgorithm( iAlgorithm ),
	m_psbVDLBuffer( nullptr ),
	m_psbTemp( nullptr ),
	m_pInterpolationRoutine( nullptr )
{
	assert( dSamplerate > 0 );
	assert( iBlocklength > 0 );

	// Define size of temp buffer depending on maximum oversampling factor
	int iTempBufferBlockLength = ( ( int ) ceil( MAX_RESAMPLING_FACTOR ) + 1 )*m_iBlockLength;
	m_psbTemp = new ITASampleBuffer( iTempBufferBlockLength, true );

	ReserveMaximumDelaySamples( fReservedMaxDelaySamples );

	m_iFadeLength = std::min( m_iBlockLength, 32 );

	if( m_iSwitchingAlgorithm == LINEAR_INTERPOLATION )
		m_pInterpolationRoutine = new CITAVDLLinearInterpolation();

	if( m_iSwitchingAlgorithm == CUBIC_SPLINE_INTERPOLATION )
		m_pInterpolationRoutine = new CITAVDLCubicSplineInterpolation();

	if( m_iSwitchingAlgorithm == WINDOWED_SINC_INTERPOLATION )
		m_pInterpolationRoutine = new CITAVDLWindowedSincInterpolation();

	Clear();
}

void CITASIMOVariableDelayLine::Clear()
{
	m_psbVDLBuffer->Zero();
	m_psbTemp->Zero();

	m_iWriteCursor = 0;
	m_lUserCursors.clear();
	m_bStarted = false;

	m_swProcess.reset();
}

void CITASIMOVariableDelayLine::WriteBlock( const ITASampleBuffer* psbInput )
{
	if( !m_bStarted )
		m_bStarted = true;

	assert( m_iWriteCursor % m_iBlockLength == 0 );
	m_psbVDLBuffer->write( psbInput, m_iBlockLength, 0, m_iWriteCursor );
	m_iWriteCursor = ( m_iWriteCursor + m_iBlockLength ) % m_iVDLBufferSize;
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

		m_psbVDLBuffer = new ITASampleBuffer( iNewBufferSize, true );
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
		ITASampleBuffer* psbNewBuffer = new ITASampleBuffer( iNewBufferSize, true );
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

bool CITASIMOVariableDelayLine::CursorExists( const int iCursorID ) const
{
	std::map< int, CITAVDLReadCursor >::const_iterator cit = m_lUserCursors.find( iCursorID );
	return ( cit != m_lUserCursors.end() );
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

	// If not started, set both
	if( !m_bStarted )
		oReadCursor.fOldReadCursorSamples = fDelaySamples;
}

void CITASIMOVariableDelayLine::SetDelayTime( const int iCursorID, const float fDelaySeconds )
{
	SetDelaySamples( iCursorID, fDelaySeconds * ( float ) m_dSampleRate );
}

void CITASIMOVariableDelayLine::ReadBlock( const int iCursorID, ITASampleBuffer* psbOutput )
{
	if( !CursorExists( iCursorID ) )
		ITA_EXCEPT1( INVALID_PARAMETER, "Could not find requested read cursor" );

	m_swProcess.start();

	// Lokale Kopie des gewünschten Algorithmus (Atomare Membervariable)
	int iAlgorithm = m_iSwitchingAlgorithm;

	// Lokale Kopie der neuen Verzögerung
	float fCurrentDelay = m_lUserCursors[ iCursorID ].fOldReadCursorSamples;
	float fNewDelay = m_lUserCursors[ iCursorID ].fNewReadCursorSamples;

	// --= Keine Änderung der Verzögerung (für rasant schnelle statische Szenen) =--

	if( fNewDelay == fCurrentDelay ) {
		// Keine Änderung der Verzögerung. Einfach Anfang der VDL in den Ausgang kopieren.
		int iReadCursor = ( m_iWriteCursor + m_iVDLBufferSize - ( int ) ceil( fCurrentDelay ) ) % m_iVDLBufferSize;
		psbOutput->cyclic_write( m_psbVDLBuffer, m_iBlockLength, iReadCursor, 0 );

		// Schreibzeiger um Blocklänge vergrößern (BlockPointerIncrement)
		m_iWriteCursor = ( m_iWriteCursor + m_iBlockLength ) % m_iVDLBufferSize;

		return;
	}


	// --= Änderung der Verzögerung =--

	// Zerlegen in Ganzzahl und Kommazahl
	int iCurrentIntDelay = ( int ) ceil( fCurrentDelay );
	float fCurrentFracDelay = ( float ) iCurrentIntDelay - fCurrentDelay;
	assert( fCurrentFracDelay >= 0.0f );  // Subsample darf nicht negativ sein
	int iNewIntDelay = ( int ) ceil( fNewDelay );
	float fNewFracDelay = ( float ) iNewIntDelay - fNewDelay;
	assert( fNewFracDelay >= 0.0f ); // Subsample darf nicht negativ sein
	int iDeltaDelay = iNewIntDelay - iCurrentIntDelay;

	// Falls Interpolation gewünscht ist, Grenzen prüfen
	if( ( iAlgorithm == LINEAR_INTERPOLATION ) ||
		( iAlgorithm == WINDOWED_SINC_INTERPOLATION ) ||
		( iAlgorithm == CUBIC_SPLINE_INTERPOLATION ) )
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
		if ((fResamplingFactor <= MIN_RESAMPLING_FACTOR) || (fResamplingFactor > MAX_RESAMPLING_FACTOR))
		{
			iAlgorithm = CROSSFADE;
		}
	}


	// --= Leseköpfe =--

	// VDL-Puffergröße wird nur addiert, damit
	int iReadCursorCurrent = ( m_iWriteCursor - iCurrentIntDelay + m_iVDLBufferSize ) % m_iVDLBufferSize;
	int iReadCursorNew = ( m_iWriteCursor - iNewIntDelay + m_iVDLBufferSize ) % m_iVDLBufferSize;
	assert( iReadCursorCurrent >= 0 ); // Cursor darf nicht negativ sein
	assert( iReadCursorNew >= 0 ); // Cursor darf nicht negativ sein


	// --= Umschaltverfahren =--

	// TODO:  - vermutlich sehen die Rümpfe für jede andere Interpolation ähnlich aus, sodass man mit getOverlap() vereinheitlichen kann. 
	//			(LinInterp schon fertig, aber erst Erfahrungen mit den anderen Verfahren sammeln...)

	int iSize;
	int iLeft, iRight; // Überlappung an den Grenzen
	switch( iAlgorithm )
	{

		// o Hartes Umschalten
	case SWITCH:
		// Direkt neue Verzögerung nehmen. Einfach kopieren. Keine Rücksicht nehmen.
		psbOutput->cyclic_write( m_psbVDLBuffer, m_iBlockLength, iReadCursorNew, 0 );

		break;

		// o Umschalten mittels Kreuzblende
	case CROSSFADE:
		// Kreuzblende mittels temporärem Puffer
		assert( m_iFadeLength <= m_psbTemp->length() ); // Zu große Blende für diesen Puffer
		m_psbTemp->cyclic_write( m_psbVDLBuffer, m_iFadeLength, iReadCursorCurrent, 0 );
		psbOutput->cyclic_write( m_psbVDLBuffer, m_iBlockLength, iReadCursorNew, 0 );

		psbOutput->Crossfade( m_psbTemp, 0, m_iFadeLength, ITASampleBuffer::CROSSFADE_FROM_SOURCE, ITASampleBuffer::COSINE_SQUARE );

		break;


		// o Umschalten durch Stauchen oder Strecken: Lineare Interpolation, Kubische Spline-Interpolation oder gefensterte Sinc-Interpolation
	default:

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


	} // end case switch

	// Neue Verzögerung speichern
	m_lUserCursors[ iCursorID ].fOldReadCursorSamples = fNewDelay;

	// Schreibzeiger inkrementieren
	// (Hinweis: Der Schreibzeiger ist immer Vielfaches der Blocklänge)
	m_iWriteCursor = ( m_iWriteCursor + m_iBlockLength ) % m_iVDLBufferSize;

	// Zeitnahme
	double t = m_swProcess.stop();	
	return;
}

// Calculate cubic spline set (second derivatives, ypp) for equidistant data
void spline_cubic_set_equidistant( const int n, const float* y, float* ypp );

// Evaluate cubic spline interpolation point using only base values (y) and second derivatives (ypp) for equidistant data
float spline_cubic_val_equidistant( const int n, const float fX, const float* y, const float* ypp );

bool CITAVDLLinearInterpolation::Interpolate( const ITASampleBuffer* pInput, int iInputLength, int iInputStartOffset, ITASampleBuffer* pOutput, int iOutputLength, int iOutputOffset /*=0*/ ) const
{

	assert( pOutput->length() >= iOutputLength + iOutputOffset );

	// Interpolation ist nur möglich, wenn der Eingabe-Offset auf dem Eingabepuffer
	// größer oder gleich 1 ist, da sonst keine Stützwerte vorhanden sind.
	assert( iInputStartOffset > 0 );
	if( iInputStartOffset < 1 )
		return false;

	// Samples, die aufgeholt (>0) bzw. abgebremst (<0) werden müssen
	int iDeltaDelay = ( iInputLength - iInputStartOffset ) - iOutputLength;

	// Resamplingfaktor
	float r = 1 + iDeltaDelay / ( float ) iOutputLength;

	// Grenzen prüfen, in denen Resampling betrieben werden kann.
	// Dies kann schon mal auftreten, wenn eine Quelle manuell versetzt wird
	// und sich dadurch eine zu hohe Relativgeschwindigkeit ergibt.
	if( ( r > 1.5 ) || ( r < 0.5 ) )
		return false;

	// TODO klären ob diese resampling grenzen überhaupt gelten, theor. gibt es keine einschränkung hier!


	// --= Resampling =--

	if( r < 1 )  // Oversampling
	{
		// Über Ausgabesamples (Laufvariable i über den Ausgangspuffer)
		// laufen und interpolierte Werte eintragen, dabei evtl. 
		// Samples des Überlappungspuffers am Anfang einbeziehen
		for( int i = 0; i < iOutputLength; i++ )
		{
			// Position in der Eingabe berechnen
			float x_input = ( i + 1 )*r;

			// Die Position des letzten Samples muss übereinstimmen mit dem letzten 
			// Eingabesample, dann wurde die Zeit erfolgreich eingeholt bzw.
			// abgebremst.
			if( i == iOutputLength - 1 )
			{
				assert( iOutputLength + iDeltaDelay == iInputLength - iInputStartOffset );
			}

			// Linkes/rechtes Nachbarsample in der Eingabe
			int a = ( int ) floor( x_input );
			int b = ( int ) ceil( x_input );

			// Relative Position zwischen den Nachbarsamples in der Eingabe
			float frac = x_input - ( float ) a;

			// Die Linke Seite liegt immer innerhalb des Ausgangs
			assert( ( a >= 0 ) && ( a < iInputLength ) );

			// Sample genau getroffen (z.B. a=b=0)
			if( a == b )
			{
				( *pOutput )[ i + iOutputOffset ] = ( *pInput )[ a ];
			}
			else
			{
				// Zwischenwert anhand linkem und rechtem Stützwert ermitteln
				assert( ( b >= 1 ) && ( b < iInputLength ) );

				// Steigung (leicht lesbare Implementierung, wird vom Compiler wegoptimiert)
				float left_val = ( *pInput )[ a ];
				float right_val = ( *pInput )[ b ];
				float m = right_val - left_val;
				float val = left_val + m*frac;
				( *pOutput )[ i + iOutputOffset ] = val;
			}
		}

	}
	else if( r > 1 ) // Undersampling
	{
		// Über Ausgabesamples (Laufvariable i über den Ausgangspuffer)
		// laufen und interpolierte Werte eintragen, dabei evtl. 
		// Samples des Überlappungspuffers am Anfang einbeziehen
		for( int i = 0; i < iOutputLength; i++ )
		{
			// Position in der Eingabe berechnen
			float x_input = ( i + 1 )*r;

			if( i == iOutputLength - 1 )
			{
				assert( x_input == ( float ) iInputLength - iInputStartOffset );
			}

			// Linkes/rechtes Nachbarsample in der Eingabe
			int a = ( int ) floor( x_input );
			int b = ( int ) ceil( x_input );

			// Relative Position zwischen den Nachbarsamples in der Eingabe
			float frac = x_input - ( float ) a;

			// Die Linke Seite liegt immer innerhalb des Ausgangs
			assert( ( a >= 0 ) && ( a < ( iInputLength ) ) );

			// Sample genau getroffen (z.B. a=b=0)
			if( a == b )
			{
				( *pOutput )[ i + iOutputOffset ] = ( *pInput )[ a ];
			}
			else
			{
				// Zwischenwert anhand linkem und rechtem Stützwert ermitteln
				assert( ( b >= 1 ) && ( b < iInputLength ) );

				// Steigung
				float m = ( *pInput )[ b ] - ( *pInput )[ a ];
				( *pOutput )[ i + iOutputOffset ] = ( *pInput )[ a ] + m*frac;
			}
		}

	}
	else // Kein Resampling; TODO evtl immer resamplen, dieser Fall sollte vor Aufruf der Interpolation bereits abgefangen werden
	{

		// Nur Kopieren
		pOutput->write( pInput, iOutputLength, iInputStartOffset );
	}

	return false;
}

bool CITAVDLCubicSplineInterpolation::Interpolate( const ITASampleBuffer* pInput, int iInputLength, int iInputStartOffset, ITASampleBuffer* pOutput, int iOutputLength, int iOutputOffset /*=0*/ ) const
{
	// Eingabe validieren
	assert( iInputStartOffset >= 2 );
	assert( iOutputLength > 0 );

	assert( pOutput->length() >= iOutputLength + iOutputOffset );

	// Samples, die aufgeholt (>0) bzw. abgebremst (<0) werden müssen
	int iDeltaDelay = ( iInputLength - iInputStartOffset ) - iOutputLength;

	// Resamplingfaktor
	float r = 1 + iDeltaDelay / ( float ) iOutputLength;


	// --= Resampling =--

	const float* pInputData = pInput->data();
	float* pOutputData = pOutput->data();

	// Return value
	float* pInputSecondDerivatives = new float[ iInputLength ];
	spline_cubic_set_equidistant( iInputLength, pInputData, pInputSecondDerivatives ); // Natural spline interpolation

	for( int i = 0; i < iOutputLength; i++ )
	{
		// Position in der Eingabe berechnen (relativ zum Anfang mit Offset)
		float fXInput = ( i + 1 )*r - 1;

		if( i == iOutputLength - 1 )
			assert( iOutputLength + iDeltaDelay == iInputLength - iInputStartOffset );

		// Spline-Segment auswerten
		float fYOutput = spline_cubic_val_equidistant( iInputLength, fXInput + iInputStartOffset, pInputData, pInputSecondDerivatives );

		pOutputData[ i + iOutputOffset ] = fYOutput;

	}

	delete[] pInputSecondDerivatives;

	return true;
}

bool CITAVDLWindowedSincInterpolation::Interpolate( const ITASampleBuffer* pInput, int iInputLength, int iInputStartOffset, ITASampleBuffer* pOutput, int iOutputLength, int iOutputOffset /*=0*/ ) const
{
	// Eingabe validieren
	assert( iInputStartOffset >= m_iWindowSize / 2 );
	assert( iOutputLength > 0 );
	assert( pOutput->length() >= iOutputLength + iOutputOffset );

	// Samples, die aufgeholt (>0) bzw. abgebremst (<0) werden müssen
	int iDeltaDelay = ( iInputLength - iInputStartOffset ) - iOutputLength;

	// Resamplingfaktor
	float r = 1 + iDeltaDelay / ( float ) iOutputLength;


	// --= Resampling =--

	const float* pInputData = pInput->data();
	float* pOutputData = pOutput->data();

	for( int i = 0; i < iOutputLength; i++ )
	{
		// Position in der Eingabe berechnen (relativ zum Anfang mit Offset)
		float fXInput = ( i + 1 )*r - 1;

		if( i == iOutputLength - 1 )
			assert( iOutputLength + iDeltaDelay == iInputLength - iInputStartOffset );

		// Fenster anwenden & Si-Rekonstruktion
		pOutputData[ i + iOutputOffset ] = 0.0f;
		for( int j = ( int ) ceil( fXInput - m_iWindowSize / 2 ); j < ( int ) floor( fXInput + m_iWindowSize / 2 ); j++ )
		{
			int iCenterIndex = j + iInputStartOffset;
			assert( iCenterIndex >= 0 && iCenterIndex < iInputLength + m_iWindowSize / 2 ); // Überlauf verhindern

			float fAmplitude = pInputData[ iCenterIndex ];

			// Relativer Abstand zum aktuellen Lesecursor in der Eingabe
			float fSincArg = fXInput - iCenterIndex + iInputStartOffset;
			assert( std::fabs( fSincArg ) <= ( float ) m_iWindowSize / 2 ); // Fensterüberlauf verhindern 

			float fSincValue = ( fSincArg != 0.0f ) ? ( sin( ITAConstants::PI_F * fSincArg ) / ( ITAConstants::PI_F * fSincArg ) ) : 1.0f;

			// Rect
			//float fWindowValue = 1.0f;

			// Hanning
			//float fWindowValue = 0.5f * (1-cos(2*PI_F*fSincArg/(float) (m_iWindowSize/2)));

			// Hamming
			//float fWindowValue = 0.54f  - 0.46f * cos(2*PI_F*fSincArg/(float) (m_iWindowSize/2));

			// Lanczos
			float a = m_iWindowSize / 2.0f;
			float fWindowValue = ( fSincArg != 0.0f ) ? ( sin( ITAConstants::PI_F * fSincArg / a ) / ( ITAConstants::PI_F * fSincArg / a ) ) : 1.0f;

			float fContribution = fWindowValue * fAmplitude * fSincValue;

			pOutputData[ i + iOutputOffset ] += fContribution;
		}
	}

	return true;
}

void spline_cubic_set_equidistant( const int n, const float* y, float* ypp )
{
	assert( n > 2 );

	// Temporärer Puffer
	float* a = new float[ 3 * n - 1 ];

	// Setup equations, save intermediate values to b
	ypp[ 0 ] = 0.0f;
	a[ 1 ] = 1.0f;  // 1+0*3
	a[ 3 ] = -1.0f; // 0+1*3
	for( int i = 1; i < n - 1; i++ )
	{
		ypp[ i ] = y[ i + 1 ] - 2 * y[ i ] + y[ i - 1 ];
		a[ 2 + ( i - 1 ) * 3 ] = 1.0f / 6.0f;
		a[ 1 + i * 3 ] = 2.0f / 3.0f;
		a[ 0 + ( i + 1 ) * 3 ] = 1.0f / 6.0f;
	}
	ypp[ n - 1 ] = 0.0f;
	a[ 2 + ( n - 2 ) * 3 ] = -1.0f;
	a[ 1 + ( n - 1 ) * 3 ] = 1.0f;

	// Lineares Gleichungssystem lösen
	a[ 1 + 1 * 3 ] = 5.0f / 6.0f;
	ypp[ 1 ] = ypp[ 1 ] - ypp[ 0 ] / 6.0f;

	float xmult;
	for( int i = 2; i < n; i++ )
	{
		xmult = a[ 2 + ( i - 1 ) * 3 ] / a[ 1 + ( i - 1 ) * 3 ];
		a[ 1 + i * 3 ] = a[ 1 + i * 3 ] - xmult * a[ 0 + i * 3 ];
		ypp[ i ] = ypp[ i ] - xmult * ypp[ i - 1 ];
	}

	// Rückwärts einsetzen
	for( int i = n - 2; 0 <= i; i-- )
		ypp[ i ] = ( ypp[ i ] - a[ 0 + ( i + 1 ) * 3 ] * ypp[ i + 1 ] ) / a[ 1 + i * 3 ];

	delete[] a;
}

float spline_cubic_val_equidistant( const int n, const float fX, const float* y, const float* ypp )
{
	assert( n > fX );

	int iXInt = ( int ) std::floor( fX );
	float fFrac = fX - iXInt;

	float y_interp = y[ iXInt ]
		+ fFrac*( ( y[ iXInt + 1 ] - y[ iXInt ] ) - ( ypp[ iXInt + 1 ] / 6.0f + ypp[ iXInt ] / 3.0f )
		+ fFrac * ( 0.5f * ypp[ iXInt ] + fFrac * ( ypp[ iXInt + 1 ] - ypp[ iXInt ] ) / 6.0f ) );

	return y_interp;
}
