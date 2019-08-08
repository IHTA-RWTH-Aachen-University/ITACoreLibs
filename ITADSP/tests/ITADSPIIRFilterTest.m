%Import the output of the c++ file "ITADSPFilterTest", where an impulse
%response of a filter with coefficients b = [1 2 1], a = [1 0.56 0.78] is generated.
%Plot the generated impulse response

ITADSPIIRFilterTest_out = ita_read( 'ITADSPIIRFilterTest_out.wav' );
%ITADSPIIRFilterTest_out = ITADSPIIRFilterTest_out .* 0.004603998475022463843231435021152719855;
%ITADSPIIRFilterTest_out.pt

ITADSPIIRFilterTest_coeffs = jsondecode( fileread( 'ITADSPIIRFilterTest_coeffs.json' ) )


ITADSPIIRFilterTest_out_uninitialized = ita_read( 'ITADSPIIRFilterTest_out_uninitialized.wav' );
ITADSPIIRFilterTest_out_identity = ita_read( 'ITADSPIIRFilterTest_out_identity.wav' );
ITADSPIIRFilterTest_out_zero = ita_read( 'ITADSPIIRFilterTest_out_zero.wav' );

ITADSPIIRFilterTest_out_all = ita_merge( ITADSPIIRFilterTest_out_uninitialized, ITADSPIIRFilterTest_out_identity, ITADSPIIRFilterTest_out_zero );
ITADSPIIRFilterTest_out_all.channelNames = { 'Uninitialized filter engine out', 'Identity filter engine out', 'Zero''d filter entine out' };
ITADSPIIRFilterTest_out_all.signalType = 'energy';
ita_plot_freq( ITADSPIIRFilterTest_out_all, 'axis', [ 100 20e3 -7e3 0 ] )