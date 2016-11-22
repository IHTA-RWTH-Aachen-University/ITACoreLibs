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
// $Id: ITADataLog.h,v 1.7 2009-01-18 02:04:10 stienen Exp $

#ifndef INCLUDE_WATCHER_ITA_DATA_LOG
#define INCLUDE_WATCHER_ITA_DATA_LOG

#include <ITABaseDefinitions.h>

#include <ITAException.h>

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

//! Basisklasse für Logdaten
/**
 * Realisiert Formattierungsfunktionen für Konsolen-/Dateiausgabe
 */
class ITALogDataBase
{
public:
	inline virtual ~ITALogDataBase() {};

	//! Hook: Ausgabe der Beschreibung des Datums (z.B. Felder) in einen Stream
	// Dies wird für den Header in der Datei verwendet
	// Zum Beispiel so: [0] Index, [1] Time, ...
	virtual std::ostream& outputDesc(std::ostream& os) const=0;

	//! Hook: Ausgabe eines konkreten Datums in einen Stream (Formattierer)
	virtual std::ostream& outputData(std::ostream& os) const=0;
};

//! Gepufferter Logger für Daten
template <class T> class ITABufferedDataLogger
{
public:
	ITABufferedDataLogger();
	ITABufferedDataLogger( int iNumItems );

	ITABufferedDataLogger(const std::string& sOutputFile, int iNumItems, bool bMatlab=true);

	virtual ~ITABufferedDataLogger();

	//! Setzt die Ausgabedatei
	/**
	 * Falls diese angegeben wird, so werden alle geloggten Daten
	 * beim Aufruf des Destruktors in diese Datei geschrieben
	 */
	void setOutputFile(const std::string& sFilename);

	std::string GetOutputFileName() const;

	//! Alle geloggten Einträge löschen
	void clear();

	//! Platz für Datenfelder reservieren
	void reserve(int iNumItems);

	//! Datum loggen
	void log(const T& oLogItem);

	//! Alle geloggten Einträge in eine Datei schreiben
	void store( std::string sFilename="" );

private:
	std::vector<T> m_vLogItems;
	std::string m_sOutputFile;
	bool m_bMatlab;
};


// Header impl to avoid explicit definitions

template <class T> ITABufferedDataLogger<T>::ITABufferedDataLogger()
	: m_bMatlab(true)
{
	// Default size for log: 100 elements
	m_vLogItems.reserve(100);
}

template< class T > ITABufferedDataLogger< T >::ITABufferedDataLogger(const std::string& sOutputFile, int iNumItems, bool bMatlab)
	: m_sOutputFile(sOutputFile), m_bMatlab(bMatlab)
{
	m_vLogItems.reserve(iNumItems);
}

template< class T > ITABufferedDataLogger< T >::~ITABufferedDataLogger()
{
	if (!m_sOutputFile.empty())
		store(m_sOutputFile);
}

template< class T > std::string ITABufferedDataLogger< T >::GetOutputFileName() const
{
	return m_sOutputFile;
}

template <class T> ITABufferedDataLogger<T>::ITABufferedDataLogger(int iNumItems)
{
	m_vLogItems.reserve(iNumItems);
}

template< class T > void ITABufferedDataLogger<T>::setOutputFile(const std::string& sFilename)
{
	m_sOutputFile = sFilename;
}

template <class T> void ITABufferedDataLogger<T>::clear() {
	m_vLogItems.clear();
}

template <class T> void ITABufferedDataLogger<T>::reserve(int iNumItems) {
	m_vLogItems.reserve(iNumItems);
}

template <class T> void ITABufferedDataLogger<T>::log(const T& oLogItem) {
	m_vLogItems.push_back(oLogItem);
}

template <class T> void ITABufferedDataLogger<T>::store(const std::string& sFilename) {
	std::ofstream os(sFilename.c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
	if (!os.is_open())
		ITA_EXCEPT1(IO_ERROR, std::string("Could not create log output file \"") + sFilename + std::string("\""));

	for (int i = 0; i<(int)m_vLogItems.size(); i++) {
		T& oItem = m_vLogItems[i];
		if (i == 0 && !m_bMatlab)
			oItem.outputDesc(os);
		else
			oItem.outputData(os);
	}

	os.close();
}

#endif // INCLUDE_WATCHER_ITA_DATA_LOG
