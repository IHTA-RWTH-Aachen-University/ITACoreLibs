#include <ITAMagnitudeSpectrum.h>
#include <ITAConstants.h>

#include <numeric>
#include <limits>

CITAMagnitudeSpectrum::CITAMagnitudeSpectrum( const int nNumBands )
	: CITASpectrum( nNumBands )
{
}

std::vector< float > CITAMagnitudeSpectrum::GetMagnitudesCopy() const
{
	return CITASpectrum::GetValuesCopy();
}

const std::vector< float >& CITAMagnitudeSpectrum::GetMagnitudes() const
{
	return CITASpectrum::GetValues();
}

void CITAMagnitudeSpectrum::SetMagnitudes( const std::vector< float >& vfMagnitudes )
{
	CITASpectrum::SetValues( vfMagnitudes );
}

void CITAMagnitudeSpectrum::SetMagnitude( const int iFrequencyBandIndex, const float fMagnitudeValue )
{
	CITASpectrum::SetValue( iFrequencyBandIndex, fMagnitudeValue );
}

// ----- ----------- -------------------

CITADecibelMagnitudeSpectrum::CITADecibelMagnitudeSpectrum( const int iNumBands )
	: CITAMagnitudeSpectrum( iNumBands )
{
	CITASpectrum::SetValueUnit( "dB" );
}

CITADecibelMagnitudeSpectrum::~CITADecibelMagnitudeSpectrum()
{

}

void CITADecibelMagnitudeSpectrum::SetIdentity()
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
		m_vfValues[ n ] = 0;
}

void CITADecibelMagnitudeSpectrum::SetZero()
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
		m_vfValues[ n ] = -std::numeric_limits< float >::infinity();
}

bool CITADecibelMagnitudeSpectrum::IsIdentity() const
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( m_vfValues[ n ] != 0.0f )
			return false;
	}

	return true;
}

bool CITADecibelMagnitudeSpectrum::IsZero() const
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( m_vfValues[ n ] != -std::numeric_limits< float >::infinity() )
			return false;
	}

	return true;
}

// ----- ----------- -------------------

CITAGainMagnitudeSpectrum::CITAGainMagnitudeSpectrum( const int iNumBands )
	: CITAMagnitudeSpectrum( iNumBands )
{
	CITASpectrum::SetValueUnit( "gain" );
}

CITAGainMagnitudeSpectrum::~CITAGainMagnitudeSpectrum()
{

}

void CITAGainMagnitudeSpectrum::SetIdentity()
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
		m_vfValues[ n ] = 1.0f;
}

void CITAGainMagnitudeSpectrum::SetZero()
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
		m_vfValues[ n ] = 0.0f;
}

bool CITAGainMagnitudeSpectrum::IsIdentity() const
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( m_vfValues[ n ] != 1.0f )
			return false;
	}

	return true;
}

bool CITAGainMagnitudeSpectrum::IsZero() const
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( m_vfValues[ n ] != 0.0f )
			return false;
	}

	return true;
}
