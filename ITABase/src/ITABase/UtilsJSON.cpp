#include <ITABase/UtilsJSON.h>
#include <libjson.h>
#include <fstream>

void ITABase::Utils::JSON::Export( const CITASpectrum* pSpectrum, const std::string& sTargetFilePath )
{
	JSONNode jnRoot;
	jnRoot.push_back( JSONNode( "name", pSpectrum->GetName() ) );
	jnRoot.push_back( JSONNode( "num_bands", pSpectrum->GetNumBands() ) );
	jnRoot.push_back( JSONNode( "value_unit", pSpectrum->GetValueUnit() ) );
	
	JSONNode jnSpectrum;
	jnSpectrum.set_name( "spectrum" );
	for( int i = 0; i < pSpectrum->GetNumBands(); i++ )
	{
		JSONNode jnBin;
		jnBin.set_name( "bin" + std::to_string( i ) );
		jnBin.push_back( JSONNode( "center_frequency", pSpectrum->GetCenterFrequencies()[ i ] ) );
		jnBin.push_back( JSONNode( "value", pSpectrum->GetValues()[ i ] ) );

		jnSpectrum.push_back( jnBin );
	}
	jnRoot.push_back( jnSpectrum );

	std::ofstream fsOut( sTargetFilePath );
	fsOut << jnRoot.write_formatted();
	fsOut.close();
}
