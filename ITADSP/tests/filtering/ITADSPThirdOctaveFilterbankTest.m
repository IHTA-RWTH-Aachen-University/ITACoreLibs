%% ITADSPThirdOctaveFilterbankTest evaluation Matlab script

% Loads the results of different filterbank implementations from the test ITADSPThirdOctaveFilterbankTest
% Requires ITA Toolbox, see http://ita-toolbox.org

%% FIR spline interpolation linear phase
fir_zero = ita_read( 'ITADSPThirdOctaveFilterbankTest_FIRSplineLinearPhase_Zeros.wav' );
fir_unity = ita_read( 'ITADSPThirdOctaveFilterbankTest_FIRSplineLinearPhase_Identity.wav' );
fir_sb = ita_read( 'ITADSPThirdOctaveFilterbankTest_FIRSplineLinearPhase_SomeBands.wav' );
fir_hp = ita_read( 'ITADSPThirdOctaveFilterbankTest_FIRSplineLinearPhase_HighPass.wav' );
fir_abs = ita_read( 'ITADSPThirdOctaveFilterbankTest_FIRSplineLinearPhase_Absorb.wav' );
fir_dir = ita_read( 'ITADSPThirdOctaveFilterbankTest_FIRSplineLinearPhase_Dir.wav' );
fir_dif = ita_read( 'ITADSPThirdOctaveFilterbankTest_FIRSplineLinearPhase_Diffr.wav' );

%% IIR Burg
iir_burg_zeros = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBurgOrder10_Zeros.wav' );
iir_burg_unity = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBurgOrder10_Identity.wav' );
iir_burg_sb = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBurgOrder10_SomeBands.wav' );
iir_burg_hp = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBurgOrder10_HighPass.wav' );
iir_burg_abs = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBurgOrder10_Absorb.wav' );
iir_burg_dir = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBurgOrder10_Dir.wav' );
iir_burg_dif = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBurgOrder10_Diffr.wav' );

%% IIR BiQuads
iir_bq_zeros = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBiquadOrder10_Zeros.wav' );
iir_bq_unity = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBiquadOrder10_Identity.wav' );
iir_bq_sb = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBiquadOrder10_SomeBands.wav' );
iir_bq_hp = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBiquadOrder10_HighPass.wav' );
iir_bq_abs = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBiquadOrder10_Absorb.wav' );
iir_bq_dir = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBiquadOrder10_Dir.wav' );
iir_bq_dif = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBiquadOrder10_Diffr.wav' );

%% Plots

if false 
    cp_zeros = ita_merge( fir_zeros, iir_burg_zeros, iir_bq_zeros );
    cp_zeros.channelNames = { 'FIR Spline-Interpolation Linear-Phase', 'IIR Burg Design Algorithm', 'IIR BiQuad filterbank structure' };
    % cp_zeros.pf % all correct
    %title( 'Zero magnitude spectrum' )

    cp_ident = ita_merge( fir_unity, iir_burg_unity, iir_bq_unity );
    cp_ident.channelNames = { 'FIR Spline-Interpolation Linear-Phase', 'IIR Burg Design Algorithm', 'IIR BiQuad filterbank structure' };
    % cp_ident.pf % low freq problems in iir burg and fir approach
    %title( 'Identity magnitude spectrum' )

    cp_some_bands = ita_merge( fir_sb, iir_burg_sb, iir_bq_sb );
    cp_some_bands.channelNames = { 'FIR Spline-Interpolation Linear-Phase', 'IIR Burg Design Algorithm', 'IIR BiQuad filterbank structure' };
    %cp_some_bands.pf
    %title( 'Some band spectrum' )

    cp_hp = ita_merge( fir_hp, iir_burg_hp, iir_bq_hp );
    cp_hp.channelNames = { 'FIR Spline-Interpolation Linear-Phase', 'IIR Burg Design Algorithm', 'IIR BiQuad filterbank structure' };
    %cp_hp.pf
    %title( 'High-pass spectrum' )
end

if true
    cp_dir = ita_merge( fir_dir, iir_burg_dir, iir_bq_dir );
    cp_dir.channelNames = { 'FIR Spline-Interpolation Linear-Phase', 'IIR Burg Design Algorithm', 'IIR BiQuad filterbank structure' };
    cp_dir.pf
    title( 'Directivity spectrum' )
end
