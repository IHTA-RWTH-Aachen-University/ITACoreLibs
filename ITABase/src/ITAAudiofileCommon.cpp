/*
   +-----------------------------------------------------------------------+
   |                                                                       |
   |  ITAFileIO  C++-Bibliothek zum Lesen und Schreiben von Audiodateien   |
   |                                                                       |
   |  (c) Copyright Institut f�r technische Akustik (ITA)                  |
   |      RWTH Aachen University of Technology                             |
   |                                                                       |
   +-----------------------------------------------------------------------+
   |                                                                       |
   |  File:     ITAAudiofileCommon.cpp                                     |
   |  Purpose:  Grundlegende Datentypdefinitionen und Hilfsfunktionen      |
   |  Authors:  Frank Wefers                                               |
   |                                                                       |
   +-----------------------------------------------------------------------+
*/
// $Id: ITAAudiofileCommon.cpp,v 1.6 2009-12-23 10:05:20 fwefers Exp $

#include "ITAAudiofileCommon.h"

#include <cstdio>

std::string toString(ITAQuantization eQuantization) {
	switch (eQuantization) {
	case ITA_INT16: return "Ganzzahlen 16-Bit";
	case ITA_INT20: return "Ganzzahlen 20-Bit";
	case ITA_INT24: return "Ganzzahlen 24-Bit";
	case ITA_INT32: return "Ganzzahlen 32-Bit";
	case ITA_FLOAT: return "Fließkomma 32-Bit";
	case ITA_DOUBLE: return "Fließkomma 64-Bit";
	default: return "Unbekannt";
	}
}

std::string toString(ITADomain eDomain) {
	return (eDomain == ITA_TIME_DOMAIN ? "Zeitbereich" : "Frequenzbereich");
}

void print(const ITAAudiofileProperties& props) {
	printf("%s | %0.1f Hz | %d Kanäle | %s | Länge: %d Samples",
		   toString(props.eDomain).c_str(),
		   props.dSamplerate,
		   props.uiChannels,
		   toString(props.eQuantization).c_str(),
		   props.uiLength);
	if (!props.sComment.empty())
		printf(" | Kommentar: \"%s\"", props.sComment.c_str());
	printf("\n");
}

