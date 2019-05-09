#include <ITAIIRUtils.h>

#include <fstream>

#ifdef WITH_JSON_SUPPORT
#include <libjson.h>
#endif

void ITADSP::ExportIIRCoefficientsToJSON( const std::string& sJSONFilePath, const CIIRCoefficients& oCoefficients )
{
#ifdef WITH_JSON_SUPPORT

	JSONNode jnCoefficients;
	jnCoefficients.push_back( JSONNode( "order", oCoefficients.uiOrder ) );

	JSONNode jnNumerator;
	jnNumerator.set_name( "numerator" );

	for( auto fVal : oCoefficients.vfNumerator )
		jnNumerator.push_back( JSONNode( fVal ) );

	jnCoefficients.push_back( jnNumerator );

	JSONNode jnDenominator;
	jnDenominator.set_name( "numerator" );

	for( auto fVal : oCoefficients.vfDenominator )
		jnDenominator.push_back( JSONNode( fVal ) );

	jnCoefficients.push_back( jnDenominator );

	std::ofstream fsOut( sJSONFilePath );
	fsOut << jnCoefficients.write_formatted();
	fsOut.close();

#else
	ITA_EXCEPT_NOT_IMPLEMENTED( "Export function not implemented or no JSON support activated for ITA DSP library" );
#endif
}
