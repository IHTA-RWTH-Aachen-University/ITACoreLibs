#include <ITASpectrum.h>
#include <ITAException.h>

CITASpectrum::CITASpectrum( const int nNumBands )
{
	if( nNumBands <= 0 )
		ITA_EXCEPT1( INVALID_PARAMETER, "Spectrum has to have at least one band" );

	m_vfCenterFrequencies.resize( nNumBands );
	m_vfValues.resize( nNumBands );
}

void CITASpectrum::SetName( const std::string& sVolatileName )
{
	m_sName = sVolatileName;
}

std::string CITASpectrum::GetName() const
{
	return m_sName;
}

int CITASpectrum::GetNumBands() const
{
	return int( m_vfCenterFrequencies.size() );
}

const std::vector< float >& CITASpectrum::GetCenterFrequencies() const
{
	return m_vfCenterFrequencies;
}

void CITASpectrum::SetCenterFrequencies( const std::vector< float >& vfCenterFrequencies )
{
	if( vfCenterFrequencies.size() != m_vfCenterFrequencies.size() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Number of bands mismatching, can not set center frequencies" );

	std::copy( vfCenterFrequencies.begin(), vfCenterFrequencies.end(), m_vfCenterFrequencies.begin() );
}

void CITASpectrum::SetValues( const std::vector< float >& vfValues )
{
	if( vfValues.size() != m_vfValues.size() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Number of values mismatching, can not set center frequencies" );

	std::copy( vfValues.begin(), vfValues.end(), m_vfValues.begin() );
}

void CITASpectrum::SetValue( const int iFrequencyBandIndex, const float fValue )
{
	if( iFrequencyBandIndex >= GetNumBands() || iFrequencyBandIndex < 0 )
		ITA_EXCEPT1( INVALID_PARAMETER, "Frequency band index out of range" );

	m_vfValues[ iFrequencyBandIndex ] = fValue;
}

std::vector< float > CITASpectrum::GetValuesCopy() const
{
	return m_vfValues;
}

void CITASpectrum::Multiply( const float fFactor )
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
		m_vfValues[ n ] *= fFactor;
}

void CITASpectrum::Multiply( const CITASpectrum& oOtherSpetrum )
{
	if( GetNumBands() != oOtherSpetrum.GetNumBands() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Number of bands mismatching, can not multiply spectra" );

	for( size_t n = 0; n < m_vfValues.size(); n++ )
		m_vfValues[ n ] *= oOtherSpetrum[ int( n ) ];
}

void CITASpectrum::Add( const float fSummand )
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
		m_vfValues[ n ] += fSummand;
}

void CITASpectrum::Add( const CITASpectrum& oOtherSpetrum )
{
	if( GetNumBands() != oOtherSpetrum.GetNumBands() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Number of bands mismatching, can not add spectra" );

	for( size_t n = 0; n < m_vfValues.size(); n++ )
		m_vfValues[ n ] += oOtherSpetrum[ int( n ) ];
}

bool CITASpectrum::CompareEqualValues( const CITASpectrum& oOtherSpectrum, const float fThreshold /*= 10.0e-10 */ ) const
{
	if( GetNumBands() != oOtherSpectrum.GetNumBands() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Number of bands mismatching, can not compare" );

	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( std::fabs( oOtherSpectrum[ int( n ) ] - m_vfValues[ n ] ) > fThreshold )
			return false;
	}

	return true;
}

const float& CITASpectrum::operator[]( int iFrequencyBandIndex ) const
{
	if( iFrequencyBandIndex >= GetNumBands() || iFrequencyBandIndex < 0 )
		ITA_EXCEPT1( INVALID_PARAMETER, "Frequency band index out of range" );

	const float& rV( m_vfValues[ iFrequencyBandIndex ] );
	return rV;
}

float& CITASpectrum::operator[]( int iFrequencyBandIndex )
{
	if( iFrequencyBandIndex >= GetNumBands() || iFrequencyBandIndex < 0 )
		ITA_EXCEPT1( INVALID_PARAMETER, "Frequency band index out of range" );

	float& rV( m_vfValues[ iFrequencyBandIndex ] );
	return rV;
}
