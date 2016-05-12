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
// $Id: DSMBCFilterPool.h 2900 2012-09-17 08:42:42Z stienen $

#ifndef INCLUDE_WATCHER_DSMBC_FILTER_POOL
#define INCLUDE_WATCHER_DSMBC_FILTER_POOL

#include <ITAConvolutionDefinitions.h>

#include <ITACriticalSection.h>
#include <ITAFFT.h>
#include <list>

// Vorwärtsdeklarationen
class DSMBCFilter;

/**
 * Diese Klasse realisiert eine Verwalter für Filterobjekte und
 * ermöglicht ein effizientes Filter-Management mit geringem Speicherverbrauch,
 * durch die automatische Wiederverwendung von Filtern.
 *
 * Nebenläufigkeit & Synchronisation:
 *
 * Instanzen der Klasse können von beliebig vielen Threads gleichzeitig benutzt werden.
 * Alle Methoden mittels synchronisiert und dürfen auch mehrfach parallel aufgerufen
 * werden (reentrant). Die Synchronisation ist blocking, aber die Wartezeiten sind
 * gering, da innerhalb des exklusiven Zugriffs nur kurze Operationen durchgeführt werden.
 *
 */

class ITA_CONVOLUTION_API DSMBCFilterPool
{
public:
	//! Konstruktor
	DSMBCFilterPool(int iBlocklength, int iMaxFilterLength, int iInitialSize);

	//! Destruktor
	/**
	 * Hinweis: Das Objekt kann nur freigegeben werden, wenn es nicht mehr benutzt wird!
	 */
	virtual ~DSMBCFilterPool();

	//! Blocklänge zurückgeben
	int getBlocklength() const;

	//! Maximale Filterlänge [Anzahl Filterkoeffizienten] zurückgeben
	int getMaxFilterlength() const;

	//! Anzahl freier Filter zurückgeben
	int getNumFreeFilters() const;

	//! Anzahl freier Filter zurückgeben
	int getNumUsedFilters() const;

	//! Anzahl freier Filter zurückgeben
	int getNumTotalFilters() const;

	//! Freies Filter anfordern
	DSMBCFilter* requestFilter();

	//! Filter wieder zur anderweitigen Benutzung freigeben
	/**
	 * Ist das Filter nicht in Benutzung, so kann es sofort weiterbenutzt werden.
	 * Ist das Filter in Benutzung, so wird es für die Weiterbenutzung freigebenen,
	 * sobald es in einem Falter (DSMBCConvolver) nicht mehr in Benutzung ist
	 */
	void releaseFilter(DSMBCFilter* pFilter);
	
private:
	int m_iBlocklength;
	int m_iMaxFilterLength;
	std::list<DSMBCFilter*> m_lpFreeFilters;		// Unbenutzte (freie) Filter im Pool
	std::list<DSMBCFilter*> m_lpUsedFilters;		// Benutzte Filter im Pool
	std::list<DSMBCFilter*> m_lpAutoFilters;		// Filter welche nicht mehr seitens den Benutzers
	                                                // gebraucht werden, aber noch in einem Falter benutzt werden
	ITACriticalSection m_csFilters;					// Exklusiver Zugriff auf die Listen
};

#endif // INCLUDE_WATCHER_DSMBC_FILTER_POOL