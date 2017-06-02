#include <ITABiquad.h>

CITABiquad::CITABiquad()
{
	Clear();
}

void CITABiquad::Clear()
{
	z[ 0 ] = z[ 1 ] = 0;
}

void CITABiquad::Process( const float* pfInputData, float* pfOutputData, const int iNumSamples )
{
	// Lokale Akkumulatoren erzeugen
	float z0, z1, z2; // w[n], w[n-1], w[n-2]

	// Lokale Akkumulatoren mit gespeicherten Werten besetzen
	z1 = z[ 0 ];
	z2 = z[ 1 ];

	for( int i = 0; i < iNumSamples; i++ )
	{
		// w[n] = x[n] - a_1*w[n-1] - a_2*w[n-2]
		z0 = oParams.g*pfInputData[ i ] - oParams.a1*z1 - oParams.a2*z2;

		// y[n] = b_0*w[n] + b_1*w[n-1] + b_2*w[n-2]
		pfOutputData[ i ] = oParams.b0*z0 + oParams.b1*z1 + oParams.b2*z2;

		// Akkumulatoren schieben
		z2 = z1;
		z1 = z0;
	}

	// Akkumulatoren für den nächsten Filterprozess speichern
	z[ 0 ] = z1;
	z[ 1 ] = z2;

	return;
}

void CITABiquad::Process( const float* pfInputData, float* out, const int nsamples, const float outputGain, const int outputMode )
{
	// Lokale Akkumulatoren
	float z0, z1, z2;
	z1 = z[ 0 ];
	z2 = z[ 1 ];

	if( outputMode == OUTPUT_ADD )
	{
		// Modus: Addieren
		for( int i = 0; i < nsamples; i++ )
		{
			z0 = oParams.g*pfInputData[ i ] - oParams.a1*z1 - oParams.a2*z2;
			out[ i ] += ( oParams.b0*z0 + oParams.b1*z1 + oParams.b2*z2 ) * outputGain;

			// Akkumulatoren schieben
			z2 = z1;
			z1 = z0;
		}
	}
	else
	{
		// Modus: Überschreiben
		for( int i = 0; i < nsamples; i++ )
		{
			z0 = oParams.g*pfInputData[ i ] - oParams.a1*z1 - oParams.a2*z2;
			out[ i ] = ( oParams.b0*z0 + oParams.b1*z1 + oParams.b2*z2 ) * outputGain;

			// Akkumulatoren schieben
			z2 = z1;
			z1 = z0;
		}
	}

	// Akkumulatoren global speichern
	z[ 0 ] = z1;
	z[ 1 ] = z2;

	return;
}

void CITABiquad::Process( const float* pfInputData, float* out, const int nsamples, const float outputGain1, const float outputGain2, const int outputMode )
{
	if( nsamples == 0 )
		return;

	// Lokale Akkumulatoren
	float z0, z1, z2;
	z1 = z[ 0 ];
	z2 = z[ 1 ];

	// Faktor für Linear-Interpolation des Gains
	float c = ( outputGain2 - outputGain1 ) / nsamples; // @todo jst: integer rounding desired?

	if( outputMode == OUTPUT_ADD )
	{
		// Modus: Addieren
		for( int i = 0; i < nsamples; i++ )
		{
			float sampleGain = outputGain1 + i*c;

			z0 = oParams.g*pfInputData[ i ] - oParams.a1*z1 - oParams.a2*z2;
			out[ i ] += ( oParams.b0*z0 + oParams.b1*z1 + oParams.b2*z2 ) * sampleGain;

			// Akkumulatoren schieben
			z2 = z1;
			z1 = z0;
		}

	}
	else
	{
		// Modus: Überschreiben
		for( int i = 0; i < nsamples; i++ )
		{
			float sampleGain = outputGain1 + i*c;

			z0 = oParams.g*pfInputData[ i ] - oParams.a1*z1 - oParams.a2*z2;
			out[ i ] = ( oParams.b0*z0 + oParams.b1*z1 + oParams.b2*z2 ) * sampleGain;

			// Akkumulatoren schieben
			z2 = z1;
			z1 = z0;
		}
	}

	// Akkumulatoren global speichern
	z[ 0 ] = z1;
	z[ 1 ] = z2;
}

CITABiquad::CParams::CParams()
	: g( 1 )
	, a1( 0 )
	, a2( 0 )
	, b0( 1 )
	, b1( 0 )
	, b2( 0 )
{
}

void CITABiquad::CParams::SetParameters( const float params[] )
{
	g = params[ 0 ];
	b0 = params[ 1 ];
	b1 = params[ 2 ];
	b2 = params[ 3 ];
	a1 = params[ 4 ];
	a2 = params[ 5 ];
}
