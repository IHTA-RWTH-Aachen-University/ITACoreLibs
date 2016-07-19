// $Id: ITANCTC.cpp 2395 2012-04-20 06:58:52Z stienen $

#include <ITANCTC.h>
#include <ITACTCUtils.h>

#include <assert.h>
#include <complex>
#include <cmath>
#include <iostream>

#include <DAFF.h>

#include <ITAConstants.h>
#include <ITAException.h>
#include <ITAHDFTSpectrum.h>
#include <ITANumericUtils.h>
#include <ITAStringUtils.h>

ITANCTC::ITANCTC( const Config& oNCTCConfig )
	: m_oConfig( oNCTCConfig )
	, m_pHRIR( NULL )
{
	m_fBeta = float( 1e-4 );

	m_iOptimization = m_oConfig.iOptimization;

	m_oHeadPose.vPos.SetToZeroVector();
	m_oHeadPose.vView.SetValues( 0, 0, -1.0f );
	m_oHeadPose.vUp.SetValues( 0, 1.0f, 0);
	//m_oHeadPose.qOrient.SetToNeutralQuaternion();

	m_sfCTC_temp.init( 2, m_oConfig.iCTCFilterLength, true );
	
	int iDFTSize = m_oConfig.iCTCFilterLength+1;
	for( int n=0; n<GetN(); n++ )
	{
		m_vdWeights.push_back( 1.0f );
		m_vpHRTFs.push_back( new ITAHDFTSpectra( m_oConfig.dSampleRate, 2, iDFTSize, true ) );
		m_vfDelayTime.push_back( float( m_oConfig.iCTCFilterLength / m_oConfig.dSampleRate / 2.0f ) );
	}

	for( int i=0; i<2; i++ )
		m_vpHelper2x2.push_back( new ITAHDFTSpectra( m_oConfig.dSampleRate, 2, iDFTSize, true ) );

	t = new ITAHDFTSpectrum( m_oConfig.dSampleRate, iDFTSize, true );
	det = new ITAHDFTSpectrum( m_oConfig.dSampleRate, iDFTSize, true );

    int l = m_oConfig.iCTCFilterLength;
    m_fft.plan( ITAFFT::FFT_R2C, l, m_sfCTC_temp[0].data(), (*m_vpHRTFs[0])[0]->data() );
    m_ifft.plan( ITAFFT::IFFT_C2R, l, (*m_vpHRTFs[0])[0]->data(), m_sfCTC_temp[0].data() );

	assert( m_oConfig.iOptimization >= 0 );
	if( m_iOptimization > 0 )
	{
		GenerateImageSources();
	}
}

ITANCTC::~ITANCTC()
{
	for( int n=0; n<GetN(); n++ )
		delete m_vpHRTFs[n];

	for( int i=0; i<2; i++ )
		delete m_vpHelper2x2[i];

	delete t, det;

	for( size_t i = 0; i < m_voImageSources.size(); i++ )
		for( size_t j = 0; j < m_voImageSources[ i ]->size(); j++ )
			delete m_voImageSources[ i ]->at( j );

	for( size_t i = 0; i < m_oCaveWalls.size(); i++ )
		delete m_oCaveWalls[ i ];

	return;
}

const ITANCTC::Config& ITANCTC::GetConfig() const
{
	return m_oConfig;
}

int ITANCTC::GetN() const
{
	return m_oConfig.N;
}

void ITANCTC::UpdateHeadPose( const Pose& oHead )
{
    m_oHeadPose = oHead;

	return;
}

bool ITANCTC::AddHRIR( const Pose& oDest, ITASampleFrame& sfDestHRIR, bool& bOutOfRange, double dReflectionFactor/* = 1.0f */ ) const
{
	if( sfDestHRIR.channels() != 2 )
		ITA_EXCEPT1( INVALID_PARAMETER, "Two channel HRIR expected" );

	// Calculate sample delay of HRIR insertion position
	VistaVector3D vConn = oDest.vPos - m_oHeadPose.vPos;
	double dDistanceMeters = double( vConn.GetLength() );
	float fLS2HeadDelaySamples = (float) dDistanceMeters / m_oConfig.fSpeedOfSound * (float) m_oConfig.dSampleRate;
	
	// 1/r attenuation due to distance law
	// Note: Gain of HRIR dataset is normalized to 1 m according to convention
	float fDistanceGain = 1 / (float) dDistanceMeters;

	// @todo jst: mit VistaQuaternion lösen
	/*
	VistaVector3D oFrom = vConn;
	oFrom.Normalize();
	VistaQuaternion qOri( Vista::ViewVector, oFrom );
	VistaQuaternion qHead2LS = qOri * m_oHeadPose.qOrient;
	float fX, fY, fZ;
	qHead2LS.GetAngles( fX, fY, fZ );

	VistaVector3D v3View = qHead2LS.GetViewDir();

	float fPhi = 180.0f / PI_F * fY;
	float fTheta = 180.0f / PI_F * fX;
	*/

	double dPhiDeg, dThetaDeg;

	VistaVector3D vDir = oDest.vPos - m_oHeadPose.vPos;
	vDir.Normalize();
	VistaVector3D vViewMinusZ = m_oHeadPose.vView * (-1.0f); // local z axis
	const VistaVector3D vRight = vViewMinusZ.Cross( m_oHeadPose.vUp ); // local x axis
	const double dAzimuthAngleDeg = atan2( vDir.Dot( vRight ), vDir.Dot( m_oHeadPose.vView ) ) * 180.0f / ITAConstants::PI_D;
	dPhiDeg = ( ( dAzimuthAngleDeg < 0.0f ) ? ( dAzimuthAngleDeg + 360.0f ) : dAzimuthAngleDeg );
	dThetaDeg = asin( vDir.Dot( m_oHeadPose.vUp ) ) * 180.0f / ITAConstants::PI_D;

	int iHRIRPreOffset = m_pHRIR->getMinEffectiveFilterOffset();
	int iHRIRFilerTaps = m_pHRIR->getMaxEffectiveFilterLength();
	int iOffset = (std::max)( 0, int( fLS2HeadDelaySamples - iHRIRPreOffset ) ); // remove starting zeros from HRIR
	
	iOffset = int( fLS2HeadDelaySamples ) + iHRIRPreOffset;

	// Check against buffer overrun, prevent if necessary (PROBLEM: LS too far away for target filter)
	if( iOffset + iHRIRFilerTaps > sfDestHRIR.length() )
		return false;

	int iRecordIndex;
	m_pHRIR->getNearestNeighbour( DAFF_OBJECT_VIEW, float( dPhiDeg ), float( dThetaDeg ), iRecordIndex, bOutOfRange );
	m_pHRIR->addFilterCoeffs( iRecordIndex, 0, sfDestHRIR[0].data() + iOffset, fDistanceGain * float( dReflectionFactor ) );
	m_pHRIR->addFilterCoeffs( iRecordIndex, 1, sfDestHRIR[1].data() + iOffset, fDistanceGain * float( dReflectionFactor ) );
	
	return true;
}

void ITANCTC::CalculateBRIR( const Pose& oLoudspeakerPose, ITASampleFrame& sfBRIR, bool& bOutOfRange, const int loudspeakerID ) const
{
	if( sfBRIR.channels() != 2 )
		ITA_EXCEPT1( INVALID_PARAMETER, "Two channel BRIR expected" );

	const int iOptimization = m_iOptimization; // Local copy of current optimization config
	const int iCTCFilterLength = sfBRIR.length();

	assert( m_voImageSources.size() > 0 && m_voImageSources[loudspeakerID-1]->size()>0);

	// get vector of all VS of this speaker
	std::vector<Config::ImageSource*>* thisSpeakersVS = m_voImageSources[loudspeakerID-1];
	std::vector<Config::ImageSource*>* visibleVS = new std::vector<Config::ImageSource*>; 
	
	DetermineVisibleImageSources(this->GetHeadPose(),thisSpeakersVS,visibleVS );
	// add original source hrtf
	ITANCTC::AddHRIR(oLoudspeakerPose, sfBRIR, bOutOfRange, 1.00 );
	// add VS hrtfs
	for (int i = 0; i < visibleVS->size(); i++)
	{
		ITANCTC::AddHRIR(visibleVS->at(i)->oPose, sfBRIR, bOutOfRange, pow(0.97,visibleVS->at(i)->m_order) );
	}
	//m_pHRIR;


	return;
}

void ITANCTC::GenerateImageSources()
{
	// create list of all wall vertices
	m_voCaveVertices.push_back(new VistaVector3D(-2.626f,0.0f,2.625f)); 
	m_voCaveVertices.push_back(new VistaVector3D(2.626f,0.0f,2.625f));
	m_voCaveVertices.push_back(new VistaVector3D(2.626f,0.0f,-2.625f));
	m_voCaveVertices.push_back(new VistaVector3D(-2.626f,0.0f,-2.625f));
	m_voCaveVertices.push_back(new VistaVector3D(-2.626f,3.3f,2.625f)); 
	m_voCaveVertices.push_back(new VistaVector3D(2.626f,3.3f,2.625f));
	m_voCaveVertices.push_back(new VistaVector3D(2.626f,3.3f,-2.625f));
	m_voCaveVertices.push_back(new VistaVector3D(-2.626f,3.3f,-2.625f));
	// right handed coordinate system!
	m_oCaveWalls.push_back(new ITANCTC::Wall(0,1,2,3,VistaVector3D(0,1,0),m_voCaveVertices)); // ground
	m_oCaveWalls.push_back(new ITANCTC::Wall(0,3,7,4,VistaVector3D(1,0,0),m_voCaveVertices)); // left wall
	m_oCaveWalls.push_back(new ITANCTC::Wall(3,2,6,7,VistaVector3D(0,0,1),m_voCaveVertices)); // back wall
	m_oCaveWalls.push_back(new ITANCTC::Wall(1,2,6,5,VistaVector3D(-1,0,0),m_voCaveVertices)); // right wall
	m_oCaveWalls.push_back(new ITANCTC::Wall(0,1,5,4,VistaVector3D(0,0,-1),m_voCaveVertices)); // front wall

	//TODO ebenen richtig setzen

	// for each speaker
	for( int n=0; n<GetN(); n++ )
	{
		m_voImageSources.push_back(new std::vector<Config::ImageSource*>);
		const Pose& oLoudspeakerPose =  GetLoudspeakerPose( n+1 ); 
		Config::ImageSource source(oLoudspeakerPose,0);
		std::vector<Config::ImageSource*>* thisSpeakersVS = m_voImageSources[n];
		propagateVS(&source,thisSpeakersVS); // calculate all image sources of the given speaker
	}
}

void ITANCTC::propagateVS(const Config::ImageSource* parent, std::vector<Config::ImageSource*>* thisSpeakersVS)
{
	if (parent->m_order >= 2) // stop calculation if order would be higher than 2
		return;

	// for each wall
	for (int w=0; w < m_oCaveWalls.size(); w++)
	{
		// vs =  parent - 2*distance*wall_norm
		//float distance = m_oCaveWalls[w]->m_oWallPlane.CalcDistance( parent->oPose.vPos);
		//float distance = (parent->oPose.vPos -  m_oCaveWalls[w]->m_oWallPlane.GetXDir()) * m_oCaveWalls[w]->m_oWallPlane.GetNormVector();
		float distance = (parent->oPose.vPos -  *(m_oCaveWalls[w]->m_voCornerVertices[0]) ) * m_oCaveWalls[w]->m_norm;

		if (distance < 0)
		{
			continue; //discard invalid VS
		}	
		VistaVector3D norm = m_oCaveWalls[w]->m_norm;//m_oWallPlane.GetNormVector();
		Config::ImageSource* newSource = new Config::ImageSource(parent->oPose,parent->m_order+1);
		newSource->oPose.vPos = parent->oPose.vPos - 2* distance* norm;
		newSource->m_iReflectedWallIdx = w;
		if (parent->m_oParentVS == NULL)
			newSource->m_oParentVS = NULL;
		else
			newSource->m_oParentVS = parent;
		// add new image source
		thisSpeakersVS->push_back(newSource);
		// propagate new VS
		propagateVS(newSource,thisSpeakersVS);
		// TODO mirror direction of speaker
	}
	
}


void ITANCTC::DetermineVisibleImageSources(  const Pose& oHeadPose, std::vector<Config::ImageSource*>* thisSpeakersVS,std::vector<Config::ImageSource*>* visibleVS ) const
{
	const Config::ImageSource* oTmpVSPointer;
	// check visibility for each of the speaker's VS 
	for (int i = 0; i < thisSpeakersVS->size(); i ++)
	{
		bool visible = true; // assumption: VS is visible
		VistaVector3D oIntersectionPoint = oHeadPose.vPos;
		oTmpVSPointer = thisSpeakersVS->at(i);
		// check line of sight between headPose and VS
		do 
		{
			

			VistaRay oTmpRay(oTmpVSPointer->oPose.vPos, oIntersectionPoint-oTmpVSPointer->oPose.vPos);

			if (m_oCaveWalls[oTmpVSPointer->m_iReflectedWallIdx]->calculateIntersection(oTmpRay,oIntersectionPoint))
			{
				if (oTmpVSPointer->m_oParentVS != NULL)
					oTmpVSPointer = oTmpVSPointer->m_oParentVS; // check if parent VS is visible as well
			}
			else
			{
				visible = false; 
				break; // stop checking -> VS is not visible
			}			
		}
		while (oTmpVSPointer->m_oParentVS != NULL);

		if (visible) // if assumption still holds
		{
			visibleVS->push_back( thisSpeakersVS->at(i));
		}

	}
}

const ITANCTC::Pose& ITANCTC::GetLoudspeakerPose( int iLoudspeakerID ) const
{
	if( iLoudspeakerID > GetN() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Loudspeaker ID (starting from 1) out of range." );

	return m_oConfig.voLoudspeaker[iLoudspeakerID-1].oPose;
}

bool ITANCTC::CalculateFilter( std::vector< ITAHDFTSpectra* >& vpCTCFilter )
{
	if( !m_pHRIR )
		return false;
	
	bool bOutOfRange = false;
	for( int n=0; n<GetN(); n++ )
	{
		m_sfCTC_temp.zero();

		switch( m_iOptimization )
		{
			case Config::OPTIMIZATION_AIXCAVE_FULLY_CLOSED:
			case Config::OPTIMIZATION_AIXCAVE_PARTIALLY_OPEN:
			case Config::OPTIMIZATION_AIXCAVE_OPEN:
				CalculateBRIR( GetLoudspeakerPose( n+1 ), m_sfCTC_temp, bOutOfRange, n+1 );
				break;
			case Config::OPTIMIZATION_NONE:
			default:
				if( AddHRIR( GetLoudspeakerPose( n+1 ), m_sfCTC_temp, bOutOfRange ) == false )
					return false;
				break;
		}

		if( bOutOfRange )
			return false;

		ITAHDFTSpectra* pHRTF( m_vpHRTFs[n] );

		// Convert HRIRs to HRTFs
		m_fft.execute( m_sfCTC_temp[0].data(), (*pHRTF)[0]->data() );
		m_fft.execute( m_sfCTC_temp[1].data(), (*pHRTF)[1]->data() );

		//pHRTF->Export( "BRIR_CalculateFilter_LS" + IntToString( n+1 ) );
	}
	
	/* Matrix to be inverted (as two-by-two row vector)
	 * a  c
	 * b  d
	 */
	ITAHDFTSpectrum* a = (*m_vpHelper2x2[0])[0];
	ITAHDFTSpectrum* b = (*m_vpHelper2x2[0])[1];
	ITAHDFTSpectrum* c = (*m_vpHelper2x2[1])[0];
	ITAHDFTSpectrum* d = (*m_vpHelper2x2[1])[1];

	// Least-squares minimization: C = WH*(HWH*-\beta)^-1
	//  using H* as the hermitian (complex conjugated) transpose of H

	int iDFTSize = m_oConfig.iCTCFilterLength+1;
	for( int n=0; n<GetN(); n++ )
	{
		ITAHDFTSpectra* pHRTF( m_vpHRTFs[n] ); // two-channel
		float fWeight = float( m_vdWeights[n] ); // diag element

		// Element wise (a and d): HWH* -> 2x2
		t->copy( (*pHRTF)[0] );
		t->mul( fWeight );
		t->mul_conj( (*pHRTF)[0] );
		n == 0 ? a->copy( t ) : a->add( t );

		t->copy( (*pHRTF)[1] );
		t->mul( fWeight );
		t->mul_conj( (*pHRTF)[1] );
		n == 0 ? d->copy( t ) : d->add( t );

		// Cross elements (b and c): HWH*
		t->copy( (*pHRTF)[1] );		
		t->mul( fWeight );
		t->mul_conj( (*pHRTF)[0] );
		n == 0 ? b->copy( t ) : b->add( t );

		t->copy( (*pHRTF)[0] );
		t->mul( fWeight );
		t->mul_conj( (*pHRTF)[1] );
		n == 0 ? c->copy( t ) : c->add( t );
	}

	// Regularize
	a->add( m_fBeta );
	d->add( m_fBeta );

	ITAHDFTSpectra abcd( m_oConfig.dSampleRate, 4, m_oConfig.iCTCFilterLength );
	abcd[0]->copyFrom( *a );
	abcd[1]->copyFrom( *b );
	abcd[2]->copyFrom( *c );
	abcd[3]->copyFrom( *d );

	// Invert via determinant
	/*
	 * d/det  -b/det
	 * -c/det  a/det
	 */
	det->copy( a );
	det->mul( d );
	t->copy( b );
	t->mul( c );
	det->sub( t );

	t->copy( d );
	d->copy( a );
	a->copy( t );
	b->mul( -1.0f );
	c->mul( -1.0f );
	a->div( det );
	b->div( det );
	c->div( det );
	d->div( det );


	// Calculate CTC filter WH*Inv (Nx2)
	ITASampleFrame sfTargetData_shift( m_sfCTC_temp.channels(), m_sfCTC_temp.length(), true );

	for( int n=0; n<GetN(); n++ )
	{
		ITAHDFTSpectra* pHRTF( m_vpHRTFs[n] ); // two-channel
		ITAHDFTSpectra* pCTCFilter( vpCTCFilter[n] ); // two-channel
		float fWeight = float( m_vdWeights[n] ); // diag element

		t->copy( a );
		t->mul_conj( (*pHRTF)[0] );
		t->mul( fWeight );
		(*pCTCFilter)[0]->copy( t );
		t->copy( b );
		t->mul_conj( (*pHRTF)[1] );
		t->mul( fWeight );
		(*pCTCFilter)[0]->add( t );

		t->copy( c );
		t->mul_conj( (*pHRTF)[0] );
		t->mul( fWeight );
		(*pCTCFilter)[1]->copy( t );
		t->copy( d );
		t->mul_conj( (*pHRTF)[1] );
		t->mul( fWeight );
		(*pCTCFilter)[1]->add( t );

		//pCTCFilter->Export( "CTCFilter_noshift_" + IntToString( n+1 ) );

		// Time-shift
		
		m_ifft.execute( (*pCTCFilter)[0]->data(), m_sfCTC_temp[0].data() );
		m_ifft.execute( (*pCTCFilter)[1]->data(), m_sfCTC_temp[1].data() );

		// Normalize after IFFT
		m_sfCTC_temp.div_scalar( float( m_sfCTC_temp.length() ) );

		// Shift the CTC filter according to desired delay
		int iShiftSamples = int( m_oConfig.dSampleRate * m_vfDelayTime[ n ] );
		if( m_vfDelayTime[ n ] < 0.0f )
			iShiftSamples = m_sfCTC_temp.length() / 2; // if invalid, shift by half length
		sfTargetData_shift.cyclic_write( m_sfCTC_temp, m_sfCTC_temp.length(), 0, iShiftSamples );
		
		m_fft.execute( sfTargetData_shift[ 0 ].data(), ( *pCTCFilter )[ 0 ]->data() );
		m_fft.execute( sfTargetData_shift[ 1 ].data(), ( *pCTCFilter )[ 1 ]->data() );

		//pCTCFilter->Export( "CTCFilter_shift_" + IntToString( n+1 ) );
	}

	return true;
}

void ITANCTC::SetHRIR( const DAFFContentIR* pHRIR )
{
	// TODO: Set m_oConfig.iCTCFilterLength according to HRIR length and working area
	// TODO: Minimize loudspeaker delay

	if( m_pHRIR != pHRIR )
	{
		m_pHRIR = pHRIR;

		// Return if HRIR is reset (NULL)
		if (!m_pHRIR)
			return;
		
		if (m_pHRIR->getProperties()->getNumberOfChannels() != 2)
			ITA_EXCEPT1(INVALID_PARAMETER, "HRIR dataset must have exactly two channels");
		
		// Get HRIR filter length
		if( m_pHRIR->getFilterLength() > m_oConfig.iCTCFilterLength )
			ITA_EXCEPT1(INVALID_PARAMETER,
						std::string("The filter length of the HRIR database \"") + m_pHRIR->getParent()->getFilename() +
						std::string("\" is larger than the CTC filters. This leads to buffer overruns."));

		// Get HRIR delay samples
		const DAFFMetadata* pHRIRMetadata = m_pHRIR->getParent()->getMetadata();

		if (!pHRIRMetadata->hasKey("DELAY_SAMPLES"))
			ITA_EXCEPT1(INVALID_PARAMETER,
						std::string("HRIR database \"") + m_pHRIR->getParent()->getFilename() +
						std::string("\" is missing a \"DELAY_SAMPLES\" metadata tag"));
		if ((pHRIRMetadata->getKeyType("DELAY_SAMPLES") != DAFFMetadata::DAFF_INT) &&
			(pHRIRMetadata->getKeyType("DELAY_SAMPLES") != DAFFMetadata::DAFF_FLOAT))
			ITA_EXCEPT1(INVALID_PARAMETER,
						std::string("The metadata tag \"DELAY_SAMPLES\" in HRIR database \"") + m_pHRIR->getParent()->getFilename() +
						std::string("\" is not numeric"));

		float fHRIRDelay = (float) pHRIRMetadata->getKeyFloat("DELAY_SAMPLES");
		if( fHRIRDelay < 0 )
			ITA_EXCEPT1(INVALID_PARAMETER,
						std::string("The metadata tag \"DELAY_SAMPLES\" in HRIR database \"") + m_pHRIR->getParent()->getFilename() +
						std::string("\" must not be negative"));


	}
}

void ITANCTC::SetBeta( float fBeta )
{
	m_fBeta = fBeta;
}

void ITANCTC::SetDelayTime( float fDelayTime )
{
	for( int n = 0; n < GetN(); n++ )
		m_vfDelayTime[ n ] = fDelayTime;
}

void ITANCTC::SetDelayTime( std::vector< float > vfDelayTime )
{
	if( int( vfDelayTime.size() ) != GetN() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Provide as many delay values as channels for NCTC" );

	for( int n = 0; n < GetN(); n++ )
		m_vfDelayTime[ n ] = vfDelayTime[ n ];
}

float ITANCTC::GetBeta()
{
	return m_fBeta;
}

std::vector< float > ITANCTC::GetDelayTime()
{
	std::vector< float > vfDelayTime( GetN() );
	for( int n = 0; n < GetN(); n++ )
		vfDelayTime[ n ] = m_vfDelayTime[ n ];
	return vfDelayTime;
}

void ITANCTC::SetOptimization( int iOptimization )
{
	if( m_voImageSources.size() == 0 && iOptimization > 0 )
		GenerateImageSources();
	m_iOptimization = iOptimization;
}

int ITANCTC::GetOptimization() const
{
	return  m_iOptimization;
}

bool ITANCTC::GetHRTF( std::vector< ITAHDFTSpectra* >& vpHRTF ) const
{
	if( m_vpHRTFs.empty() )
		return false;

	vpHRTF = m_vpHRTFs;
	return true;
}

ITANCTC::Pose ITANCTC::GetHeadPose() const
{
	return m_oHeadPose;
}

// --- Loudspeaker ---

ITANCTC::Config::Loudspeaker::Loudspeaker()
	: pDirectivity( NULL )
{
}

ITANCTC::Config::Loudspeaker::Loudspeaker( const Pose& oStaticPose )
	: pDirectivity( NULL )
{
	oPose = oStaticPose;
}

// --- ImageSource ---
ITANCTC::Config::ImageSource::ImageSource(  )
{
	m_order = -1; //invalid order
	m_oParentVS = NULL; //no parent
	m_iReflectedWallIdx = -1; //invalid wall id

}
ITANCTC::Config::ImageSource::ImageSource( int order )
{
	m_order = order;
	m_oParentVS = NULL; //no parent
	m_iReflectedWallIdx = -1; //invalid wall id
}

ITANCTC::Config::ImageSource::ImageSource(const Pose& oStaticPose, int order)
{
	oPose = oStaticPose;
	m_order = order;
	m_oParentVS = NULL; //no parent
	m_iReflectedWallIdx = -1; //invalid wall id
}

// --= Pose =--

ITANCTC::Pose& ITANCTC::Pose::operator=( const ITANCTC::Pose& oPoseRHS )
{
	vPos = oPoseRHS.vPos;
	//qOrient = oPoseRHS.qOrient;
	vView = oPoseRHS.vView;
	vUp = oPoseRHS.vUp;

	return *this;
}

void ITANCTC::Pose::SetOrientationYPRdeg( double fYaw, double fPitch, double fRoll )
{
	double yaw = grad2rad( fYaw );
	double pitch = grad2rad( fPitch );
	double roll = grad2rad( fRoll );

	double sy = sin(yaw), cy = cos(yaw);
	double sp = sin(pitch), cp = cos(pitch);
	double sr = sin(roll), cr = cos(roll);

	vView.SetValues( -sy*cp, sp, -cy*cp );
	vUp.SetValues( cy*sr + sy*sp*cr, cp*cr, -sy*sr + cy*sp*cr );

	return;
}


// --= Wall  =--
ITANCTC::Wall::Wall( const int iWallind1,const int iWallind2,const int iWallind3,const int iWallind4,const VistaVector3D& voNormVector, const std::vector<VistaVector3D*>& voCaveVertices)
{
	//					  ^ y
	//					  |
	// OpenGl Coordinates --> x  
	//					 /
	//					v z
	// copy corner vertices
	m_voCornerVertices.push_back(voCaveVertices[iWallind1]);
	m_voCornerVertices.push_back(voCaveVertices[iWallind2]);
	m_voCornerVertices.push_back(voCaveVertices[iWallind3]);
	m_voCornerVertices.push_back(voCaveVertices[iWallind4]);
	// create plane with given norm vector
	// right handed coordinate system
	//m_oWallPlane = VistaPlane(VistaVector3D(0.0,0.0,0.0),*m_voCornerVertices[0],*m_voCornerVertices[1],voNormVector);
	//m_oWallPlane = VistaPlane(*m_voCornerVertices[0],((*m_voCornerVertices[1]) - (*m_voCornerVertices[0])).GetNormalized(),((*m_voCornerVertices[2]) - (*m_voCornerVertices[0])).GetNormalized(),voNormVector);
	m_norm = voNormVector;
	//m_oWallPlane =  VistaPlane(*m_voCornerVertices[0],VistaVector3D(0.0,0.0,-1.0),VistaVector3D(1.0,0.0,0.0),voNormVector);

	//float f = m_oWallPlane.CalcDistanceToZero();

}

ITANCTC::Wall::~Wall()
{
}


bool ITANCTC::Wall::calculateIntersection(const VistaRay& ray, VistaVector3D& intersectionPoint)
{
	VistaVector3D po=intersectionPoint;
	bool t1 =ray.IntersectionTriangle(*(this->m_voCornerVertices[0]),*(this->m_voCornerVertices[1]),*(this->m_voCornerVertices[2]),intersectionPoint);
	bool t2 = ray.IntersectionTriangle(*(this->m_voCornerVertices[0]),*(this->m_voCornerVertices[2]),*(this->m_voCornerVertices[3]),po);

	if (ray.IntersectionTriangle(*(this->m_voCornerVertices[0]),*(this->m_voCornerVertices[1]),*(this->m_voCornerVertices[2]),intersectionPoint) || ray.IntersectionTriangle(*(this->m_voCornerVertices[0]),*(this->m_voCornerVertices[2]),*(this->m_voCornerVertices[3]),intersectionPoint))
	{
		return true;
	}
	else
	{
		return false;
	}

}