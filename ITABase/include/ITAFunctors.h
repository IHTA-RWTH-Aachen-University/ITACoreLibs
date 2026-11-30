/*
 * ----------------------------------------------------------------
 *
 *		ITA core libs
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany, 2015-2025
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

#ifndef INCLUDE_WATCHER_ITA_FUNCTORS
#define INCLUDE_WATCHER_ITA_FUNCTORS

#include <algorithm>
#include <functional>
#include <vector>

// Freigabe-Funktor für einzelne Instanzen
template<class T>
inline void deleteFunctor( T* pInstance )
{
	delete pInstance;
}

// Freigabe-Funktor für Arrays
template<class T>
inline void arrayDeleteFunctor( T* pArray )
{
	delete[] pArray;
}

// Freigabe-Functor für std:maps
template<class T1, class T2>
inline void mapDeleteFunctor( const std::pair<T1, T2>& elem )
{
	delete elem.second;
}

#endif // INCLUDE_WATCHER_ITA_FUNCTORS
