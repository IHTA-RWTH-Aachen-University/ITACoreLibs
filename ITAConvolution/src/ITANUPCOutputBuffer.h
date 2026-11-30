#ifndef __OUTPUTBUFFER_H__
#define __OUTPUTBUFFER_H__

#include <ITACriticalSection.h>

/*
   Die Klasse OutputBuffer realisiert den Ausgabepuffer des Falters.
   Er hat eine feste Größe und wird für eine feste Anzahl von Kanälen
   erzeugt. Eingabedaten werden Block- und Kanalweise übergeben.
   Eingabedaten werden nicht einfach hineinkopiert, sondern sie werden
   eingemischt (sampleweise Addition). Die Eingabedaten werden in
   unterschiedlichen Längen eingemischt (je nach Stufenlänge).
   Die Ausgabedaten werden immer in Blocklänge entnommen.
   Der Ausgabecursor wird daher immer in Blocklänge-Schritten erhöht.
   */

class COutputBuffer
{
public:
	static COutputBuffer* pInstance;
	unsigned int uiCursor;

	// Konstruktor
	// Wichtig: Die Länge muß Vielfaches der Blocklänge sein!
	COutputBuffer( unsigned int uiChannels, unsigned int uiBlocklength, unsigned int uiSize );

	// Destruktor
	~COutputBuffer( );

	// Puffer zurücksetzen
	void Reset( );

	//(Ausgabe)Daten lesen
	// Info: Hier wird immer genau eine Blocklänge kopiert!
	void Get( float* pfDest, unsigned int uiChannel, float fGain = 1.0 );

	/* Daten hinmischen

	   Parameter: pfDest     Zielbuffer
	   uiChannel  Kanal
	   uiOffset	 (Lese)Position
	   uiLength   Länge (Anzahl Samples)
	   */
	void Put( const float* pfSource, unsigned int uiChannel, unsigned int uiOffset, unsigned int uiLength );

	/* Daten an aktueller Position einmischen
	   (Ausgabe erfolgt dann direkt im nächsten Zyklus. Benötigt für BINAURAL-Quellen)

	   Parameter: pfDest     Zielbuffer
	   uiChannel  Kanal
	   uiLength   Länge (Anzahl Samples)
	   */
	void PutAtCursor( const float* pfSource, unsigned int uiChannel, unsigned int uiLength );

	// (Lese)Cursor weitersetzen
	void IncrementCursor( );

private:
	unsigned int uiChannels;
	unsigned int uiBlocklength;
	unsigned int uiSize;
	float** ppfData;
	ITACriticalSection csData;

	// Aufräumen (Speicher freigeben)
	void tidyup( );
};

#endif