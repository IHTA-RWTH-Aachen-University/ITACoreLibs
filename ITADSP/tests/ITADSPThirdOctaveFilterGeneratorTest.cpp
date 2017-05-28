#include <ITAThirdOctaveFIRFilterGenerator.h>
#include <ITAThirdOctaveFilterBank.h>

#include <ITAAudiofileWriter.h>
#include <ITAStringUtils.h>
#include <ITAStopwatch.h>
#include <ITASampleBuffer.h>

#include <iostream>

using namespace std;

const double dSamplerate = 44100;
const int iFilterLength = 512;


//class Biquad {
//public:
//	float g;			// Verstärkungsfaktor
//	float a1, a2;		// Nenner-Koeffizienten
//	float b0, b1, b2;	// Zähler-Koeffizienten
//	
//	Biquad() : g(1), a1(0), a2(0), b0(1), b1(0), b2(0) {
//		// Akkumulatoren löschen
//		x0 = x1 = x2 = y0 = y1 = y2 = 0;
//	}
//
//	void filter(const float* in, float* out, int nsamples) {
//		for (int i=0; i<nsamples; i++) {
//			/*
//			 * Differenzen-Gleichung für Biquadratische-Filter (Biquads)
//			 *
//			 * y[n] = g*(b0*x[n] + b1*x[n−1] + b2*x[n−2]) − a1*y[n−1] − a2*y[n−2];
//			 *
//			 * Variablen: xi => x[n-i], x0 => x[n], usw.
//			 */
//			x0 = in[i];
//			y0 = g*(b0*x0 + b1*x1 + b2*x2) - a1*y1 - a2*y2;
//			out[i] = y0;
//
//			// Werte durch Akkumulatoren schieben
//			x2 = x1;
//			x1 = x0;
//			y2 = y1;
//			y1 = y0;
//		}
//	}
//
//private:
//	// Vorherige Werte
//	float x0, x1, x2, y0, y1, y2;
//};

// Variante 2: Schneller
//class Biquad {
//public:
//	float g;			// Verstärkungsfaktor
//	float a1, a2;		// Nenner-Koeffizienten
//	float b0, b1, b2;	// Zähler-Koeffizienten
//	
//	Biquad() : g(1), a1(0), a2(0), b0(1), b1(0), b2(0), i0(0) {
//		// Akkumulatoren löschen
//		x[0] = x[1] = x[2] = y[0] = y[1] = y[2] = 0;
//	}
//
//	void filter(const float* in, float* out, int nsamples) {
//		for (int i=0; i<nsamples; i++) {
//			/*
//			 * Differenzen-Gleichung für Biquadratische-Filter (Biquads)
//			 *
//			 * y[n] = g*(b0*x[n] + b1*x[n−1] + b2*x[n−2]) − a1*y[n−1] − a2*y[n−2];
//			 *
//			 * Variablen: xi => x[n-i], x0 => x[n], usw.
//			 */
//
//			// Indizes vergangener Werte bestimmen
//			int i1 = (i0+2)%3; // Index: Ein Element zurück
//			int i2 = (i0+1)%3; // Index: Zwei Elemente zurück
//
//			float& x0 = x[i0];
//			float& x1 = x[i1];
//			float& x2 = x[i2];
//			float& y0 = y[i0];
//			float& y1 = y[i1];
//			float& y2 = y[i2];
//
//			x0 = in[i];
//			y0 = g*(b0*x0 + b1*x1 + b2*x2) - a1*y1 - a2*y2;
//			out[i] = y0;
//			i0 = (++i0 % 3);
//		}
//	}
//
//private:
//	float x[3], y[3]; // Vorherige Werte
//	int i0;	// Cursor auf das neustes Element
//};


class Biquad {
public:
	float g;			// Verstärkungsfaktor
	float a1, a2;		// Nenner-Koeffizienten
	float b0, b1, b2;	// Zähler-Koeffizienten

	// Standardkonstruktor
	Biquad()
		// Werte für idealen Übertrager setzen
		: g( 1 ), a1( 0 ), a2( 0 ), b0( 1 ), b1( 0 ), b2( 0 ), i0( 0 )
	{
		clear();
	}

	// Initialisierungskonstruktor mit Parametern
	// ACHTUNG: Reihenfolge beachten: g, b0, b1, b2, a1, a2
	Biquad( const float params[] ) {
		setParameters( params );
		clear();
	}

	virtual ~Biquad() {};

	// Parameter setzen
	// ACHTUNG: Reihenfolge beachten: g, b0, b1, b2, a1, a2
	void setParameters( const float params[] ) {
		g = params[ 0 ];
		b0 = params[ 1 ];
		b1 = params[ 2 ];
		b2 = params[ 3 ];
		a1 = params[ 4 ];
		a2 = params[ 5 ];
	}

	// Löscht alle internen Puffer
	void clear() {
		// Akkumulatoren löschen
		x[ 0 ] = x[ 1 ] = x[ 2 ] = y[ 0 ] = y[ 1 ] = y[ 2 ] = 0;
	};

	// Filtert Samples
	void filter( const float* in, float* out, int nsamples, float gain = 1 ) {

		// [fwe] Sehr flotte Implementierung: Statische Fallauflösung und
		// statische Referenzen erlauben viel Compileroptimierung! Rockt, Baby!

		for( int i = 0; i < nsamples; i++ ) {
			/*
			 * Differenzen-Gleichung für Biquadratische-Filter (Biquads)
			 *
			 * y[n] = g*(b0*x[n] + b1*x[n−1] + b2*x[n−2]) − a1*y[n−1] − a2*y[n−2];
			 *
			 * Variablen: xi => x[n-i], x0 => x[n], usw.
			 */

			if( i0 == 0 ) {
				const int i1 = 2;
				const int i2 = 1;

				float& x0 = x[ i0 ];
				float& x1 = x[ i1 ];
				float& x2 = x[ i2 ];
				float& y0 = y[ i0 ];
				float& y1 = y[ i1 ];
				float& y2 = y[ i2 ];

				x0 = in[ i ];
				y0 = g*gain*( b0*x0 + b1*x1 + b2*x2 ) - a1*y1 - a2*y2;
				out[ i ] = y0;

				i0 = 1; // Cursor increment
				continue;
			}

			if( i0 == 1 ) {
				const int i1 = 0;
				const int i2 = 2;

				float& x0 = x[ i0 ];
				float& x1 = x[ i1 ];
				float& x2 = x[ i2 ];
				float& y0 = y[ i0 ];
				float& y1 = y[ i1 ];
				float& y2 = y[ i2 ];

				x0 = in[ i ];
				y0 = g*gain*( b0*x0 + b1*x1 + b2*x2 ) - a1*y1 - a2*y2;
				out[ i ] = y0;

				i0 = 2; // Cursor increment
				continue;
			}

			if( i0 == 2 ) {
				const int i1 = 1;
				const int i2 = 0;

				float& x0 = x[ i0 ];
				float& x1 = x[ i1 ];
				float& x2 = x[ i2 ];
				float& y0 = y[ i0 ];
				float& y1 = y[ i1 ];
				float& y2 = y[ i2 ];
				x0 = in[ i ];
				y0 = g*gain*( b0*x0 + b1*x1 + b2*x2 ) - a1*y1 - a2*y2;
				out[ i ] = y0;

				i0 = 0; // Cursor increment
				continue;
			}
		}
	}

	// Filtert Samples und addiert (!) sie auf den Zielpuffer
	void filterAdd( const float* in, float* out, int nsamples, float gain = 1 ) {

		// [fwe] Sehr flotte Implementierung: Statische Fallauflösung und
		// statische Referenzen erlauben viel Compileroptimierung! Rockt, Baby!

		for( int i = 0; i < nsamples; i++ ) {
			/*
			 * Differenzen-Gleichung für Biquadratische-Filter (Biquads)
			 *
			 * y[n] = g*(b0*x[n] + b1*x[n−1] + b2*x[n−2]) − a1*y[n−1] − a2*y[n−2];
			 *
			 * Variablen: xi => x[n-i], x0 => x[n], usw.
			 */

			if( i0 == 0 ) {
				const int i1 = 2;
				const int i2 = 1;

				float& x0 = x[ i0 ];
				float& x1 = x[ i1 ];
				float& x2 = x[ i2 ];
				float& y0 = y[ i0 ];
				float& y1 = y[ i1 ];
				float& y2 = y[ i2 ];

				x0 = in[ i ];
				y0 = g*gain*( b0*x0 + b1*x1 + b2*x2 ) - a1*y1 - a2*y2;
				out[ i ] += y0;

				i0 = 1; // Cursor increment
				continue;
			}

			if( i0 == 1 ) {
				const int i1 = 0;
				const int i2 = 2;

				float& x0 = x[ i0 ];
				float& x1 = x[ i1 ];
				float& x2 = x[ i2 ];
				float& y0 = y[ i0 ];
				float& y1 = y[ i1 ];
				float& y2 = y[ i2 ];

				x0 = in[ i ];
				y0 = g*gain*( b0*x0 + b1*x1 + b2*x2 ) - a1*y1 - a2*y2;
				out[ i ] += y0;

				i0 = 2; // Cursor increment
				continue;
			}

			if( i0 == 2 ) {
				const int i1 = 1;
				const int i2 = 0;

				float& x0 = x[ i0 ];
				float& x1 = x[ i1 ];
				float& x2 = x[ i2 ];
				float& y0 = y[ i0 ];
				float& y1 = y[ i1 ];
				float& y2 = y[ i2 ];
				x0 = in[ i ];
				y0 = g*gain*( b0*x0 + b1*x1 + b2*x2 ) - a1*y1 - a2*y2;
				out[ i ] += y0;

				i0 = 0; // Cursor increment
				continue;
			}
		}
	}

private:
	float x[ 3 ], y[ 3 ]; // Puffer für vorherige Ein-/Ausgabesamples
	int i0;	// Cursor auf das neustes Element
};


// Biquad params (g, b0, b1, b2, a0, a1) for bandpasses (44100 Hz samplingrate)
static const float BIQUAD_PARAMS_FS44100[ 30 ][ 6 ] = {
	// Band 1, center frequency 25.1 Hz
		{ 0.000412768629F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.999161660004F, 0.999174462741F },
		// Band 2, center frequency 31.6 Hz
		{ 0.000519589402F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.998940532405F, 0.998960821195F },
		// Band 3, center frequency 39.8 Hz
		{ 0.000654036346F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.998659776098F, 0.998691927308F },
		// Band 4, center frequency 50.1 Hz
		{ 0.000823243631F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.998302565207F, 0.998353512737F },
		// Band 5, center frequency 63.1 Hz
		{ 0.001036181594F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.997846907818F, 0.997927636813F },
		// Band 6, center frequency 79.4 Hz
		{ 0.001304125724F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.997263836512F, 0.997391748552F },
		// Band 7, center frequency 100.0 Hz
		{ 0.001641243358F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.996514855992F, 0.996717513284F },
		// Band 8, center frequency 125.9 Hz
		{ 0.002065326377F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.995548296528F, 0.995869347247F },
		// Band 9, center frequency 158.5 Hz
		{ 0.002598704327F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.994294039757F, 0.994802591345F },
		// Band 10, center frequency 199.5 Hz
		{ 0.003269379362F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.992655802250F, 0.993461241276F },
		// Band 11, center frequency 251.2 Hz
		{ 0.004112432080F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.990499728292F, 0.991775135840F },
		// Band 12, center frequency 316.2 Hz
		{ 0.005171755419F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.987637373907F, 0.989656489161F },
		// Band 13, center frequency 398.1 Hz
		{ 0.006502181340F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.983800134263F, 0.986995637319F },
		// Band 14, center frequency 501.2 Hz
		{ 0.008172070787F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.978600590565F, 0.983655858425F },
		// Band 15, center frequency 631.0 Hz
		{ 0.010266439012F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.971473862048F, 0.979467121977F },
		// Band 16, center frequency 794.3 Hz
		{ 0.012890682045F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.961588474455F, 0.974218635910F },
		// Band 17, center frequency 1000.0 Hz
		{ 0.016174950514F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.947711035158F, 0.967650098973F },
		// Band 18, center frequency 1258.9 Hz
		{ 0.020279176270F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.928001671308F, 0.959441647460F },
		// Band 19, center frequency 1584.9 Hz
		{ 0.025398685497F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.899707599022F, 0.949202629006F },
		// Band 20, center frequency 1995.3 Hz
		{ 0.031770217479F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.858711448828F, 0.936459565042F },
		// Band 21, center frequency 2511.9 Hz
		{ 0.039678001166F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.798883752261F, 0.920643997668F },
		// Band 22, center frequency 3162.3 Hz
		{ 0.049459320559F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.711199114420F, 0.901081358883F },
		// Band 23, center frequency 3981.1 Hz
		{ 0.061508745705F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.582638518835F, 0.876982508589F },
		// Band 24, center frequency 5011.9 Hz
		{ 0.076279985833F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.395099141472F, 0.847440028334F },
		// Band 25, center frequency 6309.6 Hz
		{ 0.094284284378F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.125046933688F, 0.811431431243F },
		// Band 26, center frequency 7943.3 Hz
		{ 0.116084701477F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -0.745815302986F, 0.767830597046F },
		// Band 27, center frequency 10000.0 Hz
		{ 0.142286975825F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -0.236765641256F, 0.715426048351F },
		// Band 28, center frequency 12589.3 Hz
		{ 0.173530604455F, 1.000000000000F, 0.000000000000F, -1.000000000000F, 0.392887809542F, 0.652938791089F },
		// Band 29, center frequency 15848.9 Hz
		{ 0.210489288316F, 1.000000000000F, 0.000000000000F, -1.000000000000F, 1.055606653559F, 0.579021423368F },
		// Band 30, center frequency 19952.6 Hz
		{ 0.253899470597F, 1.000000000000F, 0.000000000000F, -1.000000000000F, 1.514866738966F, 0.492201058805F }
};

class ThirdOctaveFilterbank {
public:
	ThirdOctaveFilterbank() : m_nBands( 30 ) {
		// Initialize biquads
		for( int i = 0; i < m_nBands; i++ )
			m_oBiquads[ i ].setParameters( BIQUAD_PARAMS_FS44100[ i ] );
	}

	void setGain( int iBand, float fGain ) {
		if( iBand == 0 ) return;
		m_oBiquads[ iBand ].g = BIQUAD_PARAMS_FS44100[ iBand ][ 0 ] * fGain;
	}

	void setGains( const float* pfGains ) {
		// Hier Variante mit 3 Bändern wie in RAVEN. Band 0 wird ignoriert.
		for( int i = 1; i < m_nBands; i++ )
			m_oBiquads[ i ].g = BIQUAD_PARAMS_FS44100[ i ][ 0 ] * pfGains[ i ];
	}

	void clear() {
		for( int i = 0; i < m_nBands; i++ )
			m_oBiquads[ i ].clear();
	}

	void filter( const float* in, float* out, int nsamples ) {
		m_oBiquads[ 0 ].filter( in, out, nsamples );
		//for (int i=1; i<m_nBands; i++)
		for( int i = 1; i < 27; i++ )
			m_oBiquads[ i ].filterAdd( in, out, nsamples );
	}

private:
	int m_nBands;
	Biquad m_oBiquads[ 30 ];
};

//const int NUM_BANDS = 30;
//const int NUM_BIQUADS_PER_BAND = 2;
//// Parameters (g, b0, b1, b2, a0, a1) for biquad bandpasses
//float BIQUAD_PARAMS[30][2][6] = {
//	{ // Band 1, center frequency 25.1 Hz
//		{ 0.000412818520F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.999353490836F, 0.999368569675F },
//		{ 0.000412818520F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.999452932707F, 0.999463805543F }
//	},
//	{ // Band 2, center frequency 31.6 Hz
//		{ 0.000519668453F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.999181244883F, 0.999205141219F },
//		{ 0.000519668453F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.999307787008F, 0.999325018129F }
//	},
//	{ // Band 3, center frequency 39.8 Hz
//		{ 0.000654161589F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.998961563700F, 0.998999432713F },
//		{ 0.000654161589F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.999123017535F, 0.999150324800F }
//	},
//	{ // Band 4, center frequency 50.1 Hz
//		{ 0.000823442042F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.998680516315F, 0.998740527041F },
//		{ 0.000823442042F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.998887162558F, 0.998930436573F }
//	},
//	{ // Band 5, center frequency 63.1 Hz
//		{ 0.001036495882F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.998319584065F, 0.998414679079F },
//		{ 0.001036495882F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.998585108088F, 0.998653682944F }
//	},
//	{ // Band 6, center frequency 79.4 Hz
//		{ 0.001304623495F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.997853928255F, 0.998004612222F },
//		{ 0.001304623495F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.998196715132F, 0.998305379526F }
//	},
//	{ // Band 7, center frequency 100.0 Hz
//		{ 0.001642031591F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.997249854768F, 0.997488609356F },
//		{ 0.001642031591F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.997694880166F, 0.997867062980F }
//	},
//	{ // Band 8, center frequency 125.9 Hz
//		{ 0.002066574284F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.996461111139F, 0.996839384382F },
//		{ 0.002066574284F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.997042710162F, 0.997315523960F }
//	},
//	{ // Band 9, center frequency 158.5 Hz
//		{ 0.002600679422F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.995423401773F, 0.996022668475F },
//		{ 0.002600679422F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.996189376894F, 0.996621601800F }
//	},
//	{ // Band 10, center frequency 199.5 Hz
//		{ 0.003272504291F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.994046195915F, 0.994995453799F },
//		{ 0.003272504291F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.995063956958F, 0.995748673691F }
//	},
//	{ // Band 11, center frequency 251.2 Hz
//		{ 0.004117374042F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.992200379459F, 0.993703809857F },
//		{ 0.004117374042F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.993566202318F, 0.994650772863F }
//	},
//	{ // Band 12, center frequency 316.2 Hz
//		{ 0.005179566595F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.989699517332F, 0.992080182989F },
//		{ 0.005179566595F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.991552595916F, 0.993270246016F }
//	},
//	{ // Band 13, center frequency 398.1 Hz
//		{ 0.006514518895F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.986271265217F, 0.990040074234F },
//		{ 0.006514518895F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.988815145632F, 0.991534844909F }
//	},
//	{ // Band 14, center frequency 501.2 Hz
//		{ 0.008191540511F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.981513585152F, 0.987477981866F },
//		{ 0.008191540511F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.985048971709F, 0.989354126282F }
//	},
//	{ // Band 15, center frequency 631.0 Hz
//		{ 0.010297130033F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.974827549648F, 0.984262497729F },
//		{ 0.010297130033F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.979802592981F, 0.986615007848F }
//	},
//	{ // Band 16, center frequency 794.3 Hz
//		{ 0.012938994885F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.965314209044F, 0.980230467262F },
//		{ 0.012938994885F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.972401548910F, 0.983176298884F }
//	},
//	{ // Band 17, center frequency 1000.0 Hz
//		{ 0.016250871610F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.951616684871F, 0.975180186075F },
//		{ 0.016250871610F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.961831102112F, 0.978861982655F }
//	},
//	{ // Band 18, center frequency 1258.9 Hz
//		{ 0.020398224655F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.931679780736F, 0.968863743363F },
//		{ 0.020398224655F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.946556646239F, 0.973452966460F }
//	},
//	{ // Band 19, center frequency 1584.9 Hz
//		{ 0.025584857139F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.902387863745F, 0.960978898352F },
//		{ 0.025584857139F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.924250570860F, 0.966676906976F }
//	},
//	{ // Band 20, center frequency 1995.3 Hz
//		{ 0.032060383416F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.859029134434F, 0.951161404553F },
//		{ 0.032060383416F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.891381882208F, 0.958195505839F }
//	},
//	{ // Band 21, center frequency 2511.9 Hz
//		{ 0.040128373293F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.794527070246F, 0.938979690155F },
//		{ 0.040128373293F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.842612432927F, 0.947588221205F }
//	},
//	{ // Band 22, center frequency 3162.3 Hz
//		{ 0.050154763975F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.698396516467F, 0.923935675969F },
//		{ 0.050154763975F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.769940560408F, 0.934330352220F }
//	},
//	{ // Band 23, center frequency 3981.1 Hz
//		{ 0.062575837874F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.555470353225F, 0.905479139291F },
//		{ 0.062575837874F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.661565991254F, 0.917761199881F }
//	},
//	{ // Band 24, center frequency 5011.9 Hz
//		{ 0.077904697611F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.344713675717F, 0.883050500666F },
//		{ 0.077904697611F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.500586947761F, 0.897032624787F }
//	},
//	{ // Band 25, center frequency 6309.6 Hz
//		{ 0.096734810362F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.039128264251F, 0.856184082083F },
//		{ 0.096734810362F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.264040363156F, 0.871014458542F }
//	},
//	{ // Band 26, center frequency 7943.3 Hz
//		{ 0.119739041712F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -0.609263428715F, 0.824750764633F },
//		{ 0.119739041712F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -0.923798861116F, 0.838092987778F }
//	},
//	{ // Band 27, center frequency 10000.0 Hz
//		{ 0.147663072664F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -0.035652946085F, 0.789581873720F },
//		{ 0.147663072664F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -0.453083860519F, 0.795658385047F }
//	},
//	{ // Band 28, center frequency 12589.3 Hz
//		{ 0.181313952880F, 1.000000000000F, 0.000000000000F, -1.000000000000F, 0.153124581013F, 0.738424745950F },
//		{ 0.181313952880F, 1.000000000000F, 0.000000000000F, -1.000000000000F, 0.661119677372F, 0.754509488206F }
//	},
//	{ // Band 29, center frequency 15848.9 Hz
//		{ 0.221549024341F, 1.000000000000F, 0.000000000000F, -1.000000000000F, 1.369664262426F, 0.737724032949F },
//		{ 0.221549024341F, 1.000000000000F, 0.000000000000F, -1.000000000000F, 0.825041214547F, 0.649660106301F }
//	},
//	{ // Band 30, center frequency 19952.6 Hz
//		{ 0.269279406962F, 1.000000000000F, 0.000000000000F, -1.000000000000F, 2.066902226838F, 1.068936025620F },
//		{ 0.269279406962F, 1.000000000000F, 0.000000000000F, -1.000000000000F, 1.087569825195F, 0.371696640027F }
//	}
//};
//class ThirdOctaveFilterbank {
//public:
//	ThirdOctaveFilterbank() : m_nBands(NUM_BANDS), m_nBiquadsPerBand(NUM_BIQUADS_PER_BAND) {
//		// Initialize biquads
//		for (int i=0; i<m_nBands; i++)
//			for (int j=0; j<m_nBiquadsPerBand; j++)
//				m_oBiquads[i][j].setParameters(BIQUAD_PARAMS[i][j]);
//
//		m_pfTemp = new float[1000000];
//	}
//
//	~ThirdOctaveFilterbank() {
//		delete[] m_pfTemp;
//	}
//
//	void setGain(int iBand, float fGain) {
//		if (iBand == 0) return;
//		// Only set first biquad gain
//		m_oBiquads[iBand][0].g = BIQUAD_PARAMS[iBand][0][0] * fGain;
//	}
//
//	void setGains(const float* pfGains) {
//		// Hier Variante mit 3 Bändern wie in RAVEN. Band 0 wird ignoriert.
//		for (int i=1; i<m_nBands; i++)
//			m_oBiquads[i][0].g = BIQUAD_PARAMS[i][0][0] * pfGains[i];
//	}
//
//	void clear() {
//		for (int i=0; i<m_nBands; i++)
//			for (int j=0; j<m_nBiquadsPerBand; j++)
//				m_oBiquads[i][j].clear();
//	}
//
//	void filter(const float* in, float* out, int nsamples) {
//		for (int i=0; i<27; i++) {
//			m_oBiquads[i][0].filter(in, m_pfTemp, nsamples);
//			for (int j=1; j<m_nBiquadsPerBand-1; j++)
//				m_oBiquads[i][j].filter(m_pfTemp, m_pfTemp, nsamples);
//
//			if (i==0)
//				m_oBiquads[i][m_nBiquadsPerBand-1].filter(m_pfTemp, out, nsamples);
//			else
//				m_oBiquads[i][m_nBiquadsPerBand-1].filterAdd(m_pfTemp, out, nsamples);
//		}
//	}
//
//private:
//	int m_nBands;
//	int m_nBiquadsPerBand;
//	Biquad m_oBiquads[NUM_BANDS][NUM_BIQUADS_PER_BAND]; 
//	float* m_pfTemp;
//};

void testBiquad() {
	/*
	const float coeffs[7] = {0.0032693793622147F, 1, 0, -1, 1, -1.99265580225036F, 0.993461241275571F};

	ITASOSIIRFilter filter(3);
	filter.setFilterCoefficientsGainBA(coeffs);

	const int n=2048;
	float x[n];
	float y[n];
	for (int i=0; i<n; i++) x[i] = 0;
	x[0]=1;

	filter.process(x, y, n);
	*/

	Biquad filter;
	filter.g = 0.0032693793622147F;

	//filter.a1 = 0;
	//filter.a2 = -1;
	//filter.b0 = 1;
	//filter.b1 = -1.99265580225036F;
	//filter.b2 = 0.993461241275571F;


	// 10tes Band
	filter.b0 = 1;
	filter.b1 = 0;
	filter.b2 = -1;
	filter.a1 = -1.9940F;
	filter.a2 = 0.9950F;


	//const int n=16384;
	const int n = 10000;
	float x[ n ];
	// Dirac
	for( int i = 0; i < n; i++ ) x[ i ] = 0;
	x[ 0 ] = 1;

	ITASampleBuffer y( n );

	ITAStopWatch sw;
	sw.start();
	//filter.filter(x, y, n);
	sw.stop();
	printf( "Runtime: %s\n", timeToString( sw.mean() ).c_str() );

	// Normalize
	float peak = 0;
	for( int i = 0; i < n; i++ ) peak = std::max( peak, fabs( y[ i ] ) );
	for( int i = 0; i < n; i++ ) y[ i ] /= peak;

	writeAudiofile( "h.wav", &y, 44100.0f, ITAQuantization::ITA_INT24 );
}

void testThirdOctaveFilterbank() {
	const int n = ( 1 << 17 );
	float* x = new float[ n ];
	// Dirac
	for( int i = 0; i < n; i++ ) x[ i ] = 0;
	x[ 0 ] = 1;

	ITASampleBuffer y( n );

	CITAThirdOctaveMagnitudeSpectrum oMags;

	oMags[ 10 ] = 0.01f;
	oMags[ 11 ] = 0.001f;
	oMags[ 12 ] = 0.050f;
	oMags[ 13 ] = 0.30f;
	oMags[ 14 ] = 0.80f;
	oMags[ 3 ] = 2.0f;

	CITAThirdOctaveFilterbank* bank = CITAThirdOctaveFilterbank::Create( 44.1e3, n, CITAThirdOctaveFilterbank::IIR_BIQUADS_ORDER10 );
	bank->SetGains( oMags );

	ITAStopWatch sw;
	sw.start();
	bank->Process( x, y.GetData() );
	sw.stop();
	printf( "Runtime: %s\n", timeToString( sw.mean() ).c_str() );

	// Normalize
	float peak = 0;
	for( int i = 0; i < n; i++ ) peak = std::max( peak, fabs( y[ i ] ) );
	for( int i = 0; i < n; i++ ) y[ i ] /= peak;

	writeAudiofile( "bankout.wav", &y, 44100.0f, ITAQuantization::ITA_INT24 );

	delete[] x;
}

void testIdentity()
{
	CITAThirdOctaveMagnitudeSpectrum oMags;
	oMags.SetIdentity();

	ITASampleBuffer oFilter( iFilterLength );

	CITAThirdOctaveFIRFilterGenerator fg( dSamplerate, iFilterLength );
	fg.GenerateFilter( oMags, oFilter.GetData() );

	cout << "Filter impulse response: " << endl
		<< oFilter.ValuesToString() << endl << endl;

	writeAudiofile( "identity.wav", &oFilter, dSamplerate );
}

void testZeros()
{
	CITAThirdOctaveMagnitudeSpectrum oMags;
	oMags.SetZero();

	ITASampleBuffer oFilter( iFilterLength );

	CITAThirdOctaveFIRFilterGenerator fg( dSamplerate, iFilterLength );
	fg.GenerateFilter( oMags, oFilter.GetData() );

	cout << "Filter impulse response: " << endl
		<< oFilter.ValuesToString() << endl << endl;

	writeAudiofile( "identity.wav", &oFilter, dSamplerate );
}

void testSingleBands()
{
	ITASampleBuffer oFilter( iFilterLength );
	char buf[ 255 ];

	CITAThirdOctaveFIRFilterGenerator fg( dSamplerate, iFilterLength );

	CITAThirdOctaveMagnitudeSpectrum oMags;
	oMags.SetZero();

	for( int i = 0; i < 31; i++ ) {
		oMags[ i ] = 1;

		fg.GenerateFilter( oMags, oFilter.GetData() );
		sprintf_s( buf, "band-%d-interpolated_coeffs.dat", i + 1 );
		fg.SetDumpFilename( buf );

		cout << "Filter impulse response band " << i + 1 << ": " << endl
			<< oFilter.ValuesToString() << endl << endl;


		sprintf_s( buf, "band-%d.wav", i + 1 );
		writeAudiofile( "identity.wav", &oFilter, dSamplerate );
	}
}

void main( int, char** )
{
	//testBiquad();
	testThirdOctaveFilterbank();

	/*
	testIdentity();
	testZeros();
	testSingleBands();
	*/
}
