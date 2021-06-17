#include <ITABase/UtilsJSON.h>
#include <libjson.h>
#include <fstream>

void ITABase::Utils::JSON::Export(const CITASpectrum* pSpectrum, const std::string& sTargetFilePath)
{
	JSONNode jnRoot;
	jnRoot.push_back(JSONNode("name", pSpectrum->GetName()));
	jnRoot.push_back(JSONNode("num_bands", pSpectrum->GetNumBands()));
	jnRoot.push_back(JSONNode("value_unit", pSpectrum->GetValueUnit()));

	JSONNode jnSpectrum;
	jnSpectrum.set_name("spectrum");
	for (int i = 0; i < pSpectrum->GetNumBands(); i++)
	{
		JSONNode jnBin;
		jnBin.set_name("bin" + std::to_string(i));
		jnBin.push_back(JSONNode("center_frequency", pSpectrum->GetCenterFrequencies()[i]));
		jnBin.push_back(JSONNode("value", pSpectrum->GetValues()[i]));

		jnSpectrum.push_back(jnBin);
	}
	jnRoot.push_back(jnSpectrum);

	std::ofstream fsOut(sTargetFilePath);
	fsOut << jnRoot.write_formatted();
	fsOut.close();
}


// Statistics

JSONNode StatsToJSON(const ITABase::CStatistics& oStats)
{
	JSONNode jnStats;
	jnStats.set_name(oStats.sName);
	jnStats.push_back(JSONNode("name", oStats.sName));
	jnStats.push_back(JSONNode("N", oStats.uiNumSamples));
	jnStats.push_back(JSONNode("units", oStats.sUnits));
	jnStats.push_back(JSONNode("min", oStats.dMin));
	jnStats.push_back(JSONNode("max", oStats.dMax));
	jnStats.push_back(JSONNode("mean", oStats.dMean));
	jnStats.push_back(JSONNode("stddev", oStats.dStdDev));

	return jnStats;
}

void ITABase::Utils::JSON::Export(const ITABase::CStatistics& oStats, const std::string& sTargetFilePath)
{
	std::ofstream fsOut(sTargetFilePath);
	fsOut << StatsToJSON(oStats).write_formatted();
	fsOut.close();
}

void ITABase::Utils::JSON::Export(const std::vector<ITABase::CStatistics>& voStats, const std::string& sTargetFilePath)
{
	JSONNode jnRoot;
	jnRoot.set_name("statistics");
	for (auto& oStats : voStats)
		jnRoot.push_back(StatsToJSON(oStats));

	std::ofstream fsOut(sTargetFilePath);
	fsOut << jnRoot.write_formatted();
	fsOut.close();
}
