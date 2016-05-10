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
// $Id: ITAFade.h 2057 2011-10-24 20:08:48Z fwefers $

#ifndef INCLUDE_WATCHER_ITA_FADE
#define INCLUDE_WATCHER_ITA_FADE

// ITABase
#include <ITABaseDefinitions.h>

//! Blend-Modi (Ein-/Ausblenden)
const int ITA_FADE_IN = 0;
const int ITA_FADE_OUT = 1;

//! Blend-Funktionen
const int ITA_FADE_LINEAR = 0 << 1;	//!< Lineare Überblendung aka. Rampe
const int ITA_FADE_COSINE_SQUARE = 1 << 1;    //!< Cosinus-Quadrat Überblendung

//! Signal blenden
/**
 * Multipliziert alle Werte im Array pfData mit den entsprechenden Blendkoeffizienten.
 * Diese werden anhand der Parameter definiert.
 *
 * \param pfData		Array mit den zu blendenden Werten
 * \param iFadeLength	Länge der Blendung (darf Länge von pfData nicht überschreiten)
 * \param iFadeFlags	Blend-Parameter
 */
void ITA_BASE_API Fade(float* pfData, int iFadeLength, int iFadeFlags);

//! Signal blenden (erweitert)
/**
 * Erweiterte Blend-Funktion, welche auch die Durchführung einer Blendung in mehreren
 * Schritten erlaubt. Die Position in der Überblendung kann frei gewählt werden.
 *
 * \param pfData		Array mit den zu blendenden Werten
 * \param iFadeLength	Länge der Blendung (darf hier die Länge die  pfData nicht überschreiten)
 * \param iFadeFlags	Blend-Parameter
 * \param iOffset		Start-Position in der gesamten Blendung
 *                      (benötigt für Blenden in mehreren Schritten)
 * \param iLength       Anzahl Samples die ab Beginn von pfData modifiziert werden.
 */
void ITA_BASE_API Fade(float* pfData, int iFadeLength, int iFadeFlags, int iOffset, int iLength);

//! Signale kreuzblenden
/**
 * Führt eine Kreuzblende von pfSrc1 nach pfSrc2 durch und speichert das Ergebnis in pfDest.
 * pfDest darf auch gleich pfSrc(1|2) sein.
 *
 * \param pfSrc1		Quellpuffer (von)
 * \param pfSrc2		Quellpuffer (nach)
 * \param pfDest		Zielpuffer (von)
 * \param iFadeLength	Länge der Kreuzblende (darf Längen der drei Puffer nicht überschreiten)
 * \param iFadeFlags	Blend-Parameter
 */
void ITA_BASE_API Crossfade(const float* pfSrc1, const float* pfSrc2, float* pfDest, int iFadeLength, int iFadeFlags);

#endif // INCLUDE_WATCHER_ITA_FADE
