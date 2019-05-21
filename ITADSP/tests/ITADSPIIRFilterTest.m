%Import the output of the c++ file "ITADSPFilterTest", where an impulse
%response of a filter with coefficients b = [1 2 1], a = [1 0.56 0.78] is generated.
%Plot the generated impulse response

ITADSPIIRFilterTest_out = ita_read( 'ITADSPIIRFilterTest_out.wav' );
%ITADSPIIRFilterTest_out = ITADSPIIRFilterTest_out .* 0.004603998475022463843231435021152719855;
ITADSPIIRFilterTest_out.pt

ITADSPIIRFilterTest_coeffs = jsondecode( fileread( 'ITADSPIIRFilterTest_coeffs.json' ) )
