#include <ITAIIRFilterGenerator.h>
#include <ITAException.h>

void ITADSP::IIRFilterGenerator::Yulewalk( const ITABase::CFiniteImpulseResponse& oIR, CIIRCoefficients& oCoeffs )
{
	// a bit inefficient ... 
	//oCoeffs.InitializeOrder( oCoeffs.uiOrder );

	ITA_EXCEPT_NOT_IMPLEMENTED;
}


void ITADSP::IIRFilterGenerator::Burg(const ITABase::CFiniteImpulseResponse& oIR, CIIRCoefficients& oCoeffs) {
	//oIR -> targe impulse response -> x,     filter order = 	oCoeffs.uiOrder -> p
	float k;
	int buffer_length = oIR.GetLength() - 1;
	ITASampleBuffer efp(buffer_length);
	ITASampleBuffer ebp(buffer_length);
	ITASampleBuffer efp_temp(buffer_length);

	oIR.read(efp.GetData(), buffer_length, 1); //read oIR 1:end
	oIR.read(ebp.GetData(), buffer_length, 0); //read oIR 0:end - 1

	std::vector<float> a_temp;
	a_temp.resize(oCoeffs.uiOrder + 1);
	
	oCoeffs.vfNumerator[0] = InnerProduct( oIR.GetData(), oIR.GetData(), oIR.GetLength()) / oIR.GetLength();
	oCoeffs.vfDenominator[0] = 1.0f;
	oCoeffs.is_ARMA = false;
	oCoeffs.design_algorithm = "Burg"; //record that the Burg algorithm was used to generate the coefficients

	for (int m = 0; m < oCoeffs.uiOrder; m++) {
		k = (-2 * InnerProduct(ebp.GetData(), efp.GetData()+m, buffer_length)) / 
			(InnerProduct(efp.GetData()+m,efp.GetData()+m, buffer_length) + InnerProduct(ebp.GetData(),ebp.GetData(), buffer_length));
		
		buffer_length--;
		
		efp_temp = efp;
		efp_temp.MulAdd(ebp, k, 0, m, buffer_length); //makes sure efp and abp are added in correct alignment 
		ebp.MulAdd(efp, k, m, 0,  buffer_length);
		efp = efp_temp;
	
		for (int j = 0; j <= m; j++) 
			a_temp[j+1] = oCoeffs.vfDenominator[j + 1] + (k*oCoeffs.vfDenominator[m - j]);
		
		for (int i = 1; i <= m+1; i++)
			oCoeffs.vfDenominator[i] = a_temp[i];
			
		oCoeffs.vfNumerator[0] = (1.0f - pow(k,2)) * oCoeffs.vfNumerator[0];
	}
	oCoeffs.vfNumerator[0] = sqrt( oCoeffs.vfNumerator[0] * oIR.GetLength() );
}


float ITADSP::IIRFilterGenerator::InnerProduct( const float *x, const float *y, const int length ) {
	//calculate the inner product of two sample buffer inputs. Lenghts of the inputs must be equal

	float out = 0.0f;
	for (int i = 0; i < length; i++) {
		out += x[i] * y[i];
	}

	return out;
}