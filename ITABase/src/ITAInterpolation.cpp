#include <ITAInterpolation.h>

#include <ITAConstants.h>
#include <ITASampleBuffer.h>
#include <ITANumericUtils.h>

#include <cassert>
#include <vector>

// Calculate cubic spline set (second derivatives, ypp) for equidistant data
void spline_cubic_set_equidistant( const int n, const float* y, std::vector< float >& ypp );

// Evaluate cubic spline interpolation point using only base values (y) and second derivatives (ypp) for equidistant data
float spline_cubic_val_equidistant( const float fX, const float* y, const std::vector< float >& ypp );

bool CITASampleLinearInterpolation::Interpolate( const ITASampleBuffer* pInput, const int iInputLength, const int iInputStartOffset, ITASampleBuffer* pOutput, const int iOutputLength, const int iOutputOffset /*=0*/ ) const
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
				assert( std::lroundf( x_input ) == iInputLength - iInputStartOffset );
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

bool CITASampleCubicSplineInterpolation::Interpolate( const ITASampleBuffer* pInput, const int iInputLength, const int iInputStartOffset, ITASampleBuffer* pOutput, const int iOutputLength, const int iOutputOffset /*=0*/ ) const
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
	std::vector< float > vfInputSecondDerivatives( iInputLength );
	spline_cubic_set_equidistant( iInputLength, pInputData, vfInputSecondDerivatives ); // Natural spline interpolation

	for( int i = 0; i < iOutputLength; i++ )
	{
		// Position in der Eingabe berechnen (relativ zum Anfang mit Offset)
		float fXInput = ( i + 1 )*r - 1;

		if( i == iOutputLength - 1 )
			assert( iOutputLength + iDeltaDelay == iInputLength - iInputStartOffset );

		// Spline-Segment auswerten
		float fYOutput = spline_cubic_val_equidistant( fXInput + iInputStartOffset, pInputData, vfInputSecondDerivatives );

		pOutputData[ i + iOutputOffset ] = fYOutput;

	}

	return true;
}

bool CITASampleWindowedSincInterpolation::Interpolate( const ITASampleBuffer* pInput, const int iInputLength, const int iInputStartOffset, ITASampleBuffer* pOutput, const int iOutputLength, const int iOutputOffset /*=0*/ ) const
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

void spline_cubic_set_equidistant( const int n, const float* y, std::vector< float >& ypp )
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

float spline_cubic_val_equidistant( const float fX, const float* y, const std::vector< float >& ypp )
{
	assert( ypp.size() > fX );

	int iXInt = ( int ) std::floor( fX );
	float fFrac = fX - iXInt;

	if( fFrac < ITAConstants::EPS_F_L )
		return y[ iXInt ];

	float y_interp = y[ iXInt ]
		+ fFrac*( ( y[ iXInt + 1 ] - y[ iXInt ] ) - ( ypp[ iXInt + 1 ] / 6.0f + ypp[ iXInt ] / 3.0f )
		+ fFrac * ( 0.5f * ypp[ iXInt ] + fFrac * ( ypp[ iXInt + 1 ] - ypp[ iXInt ] ) / 6.0f ) );

	return y_interp;
}
