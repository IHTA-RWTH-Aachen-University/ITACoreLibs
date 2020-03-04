%% ITADSPThirdOctaveFilterbankTest evaluation Matlab script

% Loads the results of filterbanks from the test ITADSPThirdOctaveFilterbankTest
% Requires ITA Toolbox, see http://ita-toolbox.org

iir_ident = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBiquad_Identity.wav' );
%iir_ident.signalType = 'energy';
iir_ident.channelNames = { 'Identity' };
iir_ident.pf

test_iir_ident = ita_normalize_dat( ita_merge( ita_demosound, ita_convolve( ita_demosound, iir_ident ) ), 'allchannels', true );
test_iir_ident2 = ita_normalize_spk( ita_merge( ita_demosound, ita_convolve( ita_demosound, iir_ident ) ), 'allchannels', true );
test_iir_ident2.play


iir_zeros = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBiquad_Zeros.wav' );
iir_zeros.channelNames = { 'Zeros' };
iir_zeros.pf
% 
% fdatool
% 
% SOS =
% 
%     1.0000         0   -1.0000    1.0000    0.2606    0.8247
%     1.0000         0   -1.0000    1.0000   -0.8148    0.8398
%     1.0000         0   -1.0000    1.0000   -0.5621    0.6067
%     1.0000         0   -1.0000    1.0000    0.0527    0.5859
%     1.0000         0   -1.0000    1.0000   -0.2483    0.5095
% 
% G
% 
% G =
% 
%     0.2843
%     0.2843
%     0.2544
%     0.2544
%     0.2452
%     1.0000
% 


ITADSPThirdOctaveFilterbankTest_IIRBiquad_Zeros = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBiquad_Zeros.wav' );
ITADSPThirdOctaveFilterbankTest_IIRBiquad_SomeBands = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBiquad_SomeBands.wav' );


ITADSPThirdOctaveFilterbankTest_IIRBiquad_Zeros.channelNames = { 'Zero' };
ITADSPThirdOctaveFilterbankTest_IIRBiquad_Zeros.pf

ITADSPThirdOctaveFilterbankTest_IIRBiquad_SomeBands.pf

%% FIR
fir_zeros = ita_read( 'ITADSPThirdOctaveFilterbankTest_FIR_Zeros.wav' );
fir_zeros.signalType = 'power';
fir_unity = ita_read( 'ITADSPThirdOctaveFilterbankTest_FIR_Identity.wav' );
fir_unity.signalType = 'power';
fir_sb = ita_read( 'ITADSPThirdOctaveFilterbankTest_FIR_SomeBands.wav' );
fir_sb.signalType = 'power';

fir_sb_unity = fir_sb.ch( 1 );
for n = 2:fir_sb.nChannels
    fir_sb_unity = fir_sb_unity + fir_sb.ch( n );
end

fir_all = ita_merge( fir_zeros, fir_unity, fir_sb );

fir_all.pf


%% IIR Burg
iir_burg_zeros = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBurg_Zeros.wav' );
iir_burg_unity = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBurg_Identity.wav' );
iir_burg_unity_half = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBurg_IdentityHalfEnergy.wav' );
iir_burg_sb = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBurg_SomeBands.wav' );
iir_burg_hp = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIRBurg_HighPass.wav' );

iir_burg_sb_unity = iir_burg_sb.ch( 1 );
for n = 2:iir_burg_sb.nChannels
    iir_burg_sb_unity = iir_burg_sb_unity + iir_burg_sb.ch( n );
end

iir_burg_all = ita_merge( iir_burg_zeros, iir_burg_unity, iir_burg_unity_half, iir_burg_sb, iir_burg_hp );
iir_burg_all.channelNames = { 'zero', 'ident', 'ident half energy', 'some bands', 'high pass' };
iir_burg_all.pf

