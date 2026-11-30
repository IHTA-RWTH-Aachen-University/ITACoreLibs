#ifndef IW_ITA_NUP_CONV_FILTERCOMPONENT_H__
#define IW_ITA_NUP_CONV_FILTERCOMPONENT_H__

// Forwards
class IConvolution;
class ITASampleBuffer;
class ITASampleFrame;

//! Klasse für 2-Kanal Filterkomponenten
/**
 * \image html Filterkomponente.png
 *
 * Eine Filterkomponente ist ein Array von Filterkoeffizienten, dessen Offset (Position)
 * auf ein festes Segment festgelegt ist. In dieser Falterversion (Binaural) haben alle
 * Filterkomponenten zwei Kanäle.
 *
 * Passt auf eine Stufe!
 * TODO: Genauere Beschreibung
 */
// class ITA_CONVOLUTION_API ITANUFilterComponent
{
	// public:
	//	//! Übergeordneten Falter zurückgeben
	//	virtual ITANUPC::IConvolution* getParent() const=0;
	//
	//	//! Startsegment zurückgeben
	//	/**
	//	 * Diese Methode gibt den Index des Segments zurück,
	//	 * an dem diese Filterkomponente plaziert ist.
	//	 */
	//	virtual unsigned int getStartSegment() const=0;
	//
	//	//! Offset zurückgeben
	//	/**
	//	 * Diese Methode gibt den Offset zurück,
	//	 * d.h. dessen Position (Startsample) in der Impulsantwort.
	//	 */
	//	virtual unsigned int getOffset() const=0;
	//
	//	//! Anzahl Filterkoeffizienten zurückgeben
	//	/**
	//	 * Gibt die Anzahl Filterkoeffizienten (taps) zurück
	//	 */
	//	virtual unsigned int getLength() const=0;
	//
	//	//! Zurückgeben ob die Filterkomponente für die Benutzung zugewiesen ist
	//	/**
	//	 * \return true, falls die Filterkomponente im Falter zur Benutzung zugewiesen ist.
	//	 */
	//	virtual bool isPlacedForUse() const=0;
	//
	//	//! Zurückgeben ob die Filterkomponente benutzt wird
	//	/**
	//	 * \return true, falls die Filterkomponente im Falter in Benutzung ist.
	//	 */
	//	virtual bool isInUse() const=0;
	//
	//	//! Filterkomponente freigeben
	//	/**
	//	 * Gibt die Filterkomponente zur Freigabe frei.
	//	 * Die tatsächliche Freigabe erfolgt, wenn sie nicht mehr benutzt wird.
	//	 */
	//	virtual void release()=0;
	//
	//	//! Filterkoeffizienten laden
	//	/**
	//	 * Lädt neue Filterkoeffizienten.
	//	 * Dies ist nur möglich, wenn die Filterkomponente unbenutzt ist.
	//	 * ui{Left|Right}DataLength dienen dazu auch aus kürzeren (<getLength())
	//	 * Quellpuffern laden zu können. Die restlichen Taps werden dann intern Null gesetzt.
	//	 *
	//	 * Hinweis: Dies führt entsprechende Konditionierungsarbeiten durch (FFTs, etc.)
	//	 */
	//	virtual void load(const float* pfLeftData, unsigned int uiLeftDataLength,
	//		              const float* pfRightData, unsigned int uiRightDataLength)=0;
	//
	//	//! Filterkoeffizienten laden
	//	/**
	//	 * Lädt neue Filterkoeffizienten.
	//	 * Dies ist nur möglich, wenn die Filterkomponente unbenutzt ist.
	//	 * Er darf nicht länger als die maximale Filterlänge sein,
	//	 * darf aber durchaus kürzer sein.
	//	 * Die restlichen Taps werden dann intern mit Null gesetzt.
	//	 *
	//	 * Hinweis: Dies führt entsprechende Konditionierungsarbeiten durch (FFTs, etc.)
	//	 */
	//	virtual void load(const ITASampleBuffer* psbLeftFilter,
	//		              const ITASampleBuffer* psbRightFilter)=0;
	//
	//	//! Filterkoeffizienten laden
	//	/**
	//	 * Lädt neue Filterkoeffizienten.
	//	 * Dies ist nur möglich, wenn die Filterkomponente unbenutzt ist.
	//	 * Der SampleFrame muss genau zwei Kanäle haben.
	//	 * Er darf nicht länger als die maximale Filterlänge sein,
	//	 * darf aber durchaus kürzer sein.
	//	 * Die restlichen Taps werden dann intern mit Null gesetzt.
	//	 *
	//	 * Hinweis: Dies führt entsprechende Konditionierungsarbeiten durch (FFTs, etc.)
	//	 */
	//	virtual void load(const ITASampleFrame* psfData)=0;
	//
	// protected:
	//	// Geschützer Destruktor
	//	virtual ~ITANUFilterComponent() { };
	//};

#endif // IW_ITA_NUP_CONV_FILTERCOMPONENT_H__
