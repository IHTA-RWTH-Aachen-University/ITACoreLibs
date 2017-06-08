#include <ITAAmplitudeSpectrum.h>
#include <ITAConstants.h>

#include <numeric>

CITAAmplitudeSpectrum::CITAAmplitudeSpectrum( const int nNumBands )
	: CITASpectrum( nNumBands )
{
	SetValueUnit( "factor" );
}

std::vector< float > CITAAmplitudeSpectrum::GetAmplitudesCopy() const
{
	return CITASpectrum::GetValuesCopy();
}

const std::vector< float >& CITAAmplitudeSpectrum::GetAmplitudes() const
{
	return CITASpectrum::GetValues();
}

void CITAAmplitudeSpectrum::SetAmplitudes( const std::vector< float >& vfAmplitudes )
{
	CITASpectrum::SetValues( vfAmplitudes );
}

void CITAAmplitudeSpectrum::SetAmplitude( const int iFrequencyBandIndex, const float fAmplitudeValue )
{
	CITASpectrum::SetValue( iFrequencyBandIndex, fAmplitudeValue );
}

void CITAAmplitudeSpectrum::SetIdentity()
{
	std::fill( m_vfValues.begin(), m_vfValues.end(), 1.0f );
}

void CITAAmplitudeSpectrum::SetZero()
{
	std::fill( m_vfValues.begin(), m_vfValues.end(), 0.0f );
}

bool CITAAmplitudeSpectrum::IsIdentity() const
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( m_vfValues[ n ] != 1.0f )
			return false;
	}

	return true;
}

bool CITAAmplitudeSpectrum::IsZero() const
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( m_vfValues[ n ] != 0.0f )
			return false;
	}

	return true;
}
