/*
* ----------------------------------------------------------------
*
*		ITA core libs
*		(c) Copyright Institute of Technical Acoustics (ITA)
*		RWTH Aachen University, Germany, 2015-2016
*
* ----------------------------------------------------------------
*				    ____  __________  _______
*				   //  / //__   ___/ //  _   |
*				  //  /    //  /    //  /_|  |
*				 //  /    //  /    //  ___   |
*				//__/    //__/    //__/   |__|
*
* ----------------------------------------------------------------
*
*/
// $Id: ITAStreamSource.h,v 1.7 2008-12-12 12:52:43 fwefers Exp $

#ifndef INCLUDE_WATCHER_ITA_STREAMDATASOURCE
#define INCLUDE_WATCHER_ITA_STREAMDATASOURCE

#include <ITAStreamingDefinitions.h>
#include <ITAStreamingProperties.h>
#include <ITAStreamingState.h>

#include <ITASampleFrame.h>

//#include <ITAAtomicPrimitives.h>

class ITA_STREAMING_API ITAStreamingSource
{
public:
    //! Destruktor
	virtual ~ITAStreamingSource() {}

	//! Returns the properties of the audio stream
	virtual const ITAStreamingProperties& GetStreamProperties() const=0;

	//! Returns the data (samples) of a specific channel of the audio stream
	// DOKU:
	//! Blockzeiger abrufen
	/**
	 * Diese Methode gibt den Zeiger auf das float-Array zurück,
	 * in dem der nächsten Block Daten gespeichert ist. Solch ein
	 * Zeiger wird auch Blockzeiger genannt.
	 *
	 * \param uiChannel Index des Kanals (Wertebereich: [0, Kanäle-1])
	 * \param pStreamInfo Zustandsinformationen des Streams (niemals nullptr)
	 *
	 * \return Zeiger auf das float-Array mit den nächsten Daten
	 *         des angegebenen Kanals
	 *
	 * \note Falls momentan keine Daten verfügbar sind,
	 *       wird der <b>Nullzeiger</b> zurückgegeben.
	 *
	 * \note <b>Testen</b> Sie die <b>Verfügbarkeit von Daten</b> durch den Aufruf 
	 *       der Methode mit einem beliebigen gültigen Kanal und bWaitForData==false.
	 *       Erhalten Sie in diesem Falle den Nullzeiger zurück, sind keine 
	 *       Daten verfügbar.
	 *
	 * \warning Der Aufruf der Methode mit einem ungültigen Index (siehe Wertebereich)
	 *          führt <b>auch</b> zur Rückgabe eines <b>Nullzeigers</b>.
	 */

	// Important: Nicht reentrant. wird nicht geprüft. Falls passiert BUMM!!
	// Darf niemals Null zurückgeben!!!
	virtual const ITASampleFrame& GetStreamData(const ITAStreamingState& oState)=0;	
	
	// TODO: Braucht man das ganze noch?

	////! Anzahl der Benutzungen der Datenquelle zurückgeben
	//virtual int GetNumReferences();

	////! Entfernt alle Referenzen (setzt Referenzzähler auf 0)
	//virtual void ClearReferences();

	////! Benutzung vermerken
	///**
	// * Erlaubt Benutzern der Datenquelle ihre Benutzung zu vermerken.
	// * Die Implementierung erfolg mittels Referenzzählern. Auf diese
	// * einfache Weise kann sichergestellt werden, das eine Datenquelle
	// * nicht gelöscht wird, sofern sie noch benutzt wird.
	// *
	// * \return Anzahl der Referenzen nach dem Hinzufügen
	// */
	//virtual int AddReference();

	////! Benutzung vermerken
	///**
	// * Erlaubt Benutzern der Datenquelle ihre Benutzung zu vermerken.
	// * Die Implementierung erfolg mittels Referenzzählern. Auf diese
	// * einfache Weise kann sichergestellt werden, das eine Datenquelle
	// * nicht gelöscht wird, sofern sie noch benutzt wird.
	// *
	// * \return Anzahl der Referenzen nach dem Entfernen
	// */
	//virtual int RemoveReference();

protected:
	//! Geschützter Standardkonstruktor
	ITAStreamingSource() {};

private:
	//ITAAtomicInt m_iRefCount;
};

#endif // INCLUDE_WATCHER_ITA_STREAMDATASOURCE
