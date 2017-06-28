%% ITADSPThirdOctaveFilterbankTest evaluation Matlab script

% Loads the results of filterbanks from the test ITADSPThirdOctaveFilterbankTest
% Requires ITA Toolbox, see http://ita-toolbox.org

iir_ident = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIR_Identity.wav' );
%iir_ident.signalType = 'energy';
iir_ident.channelNames = { 'Identity' };
iir_ident.pf

test_iir_ident = ita_normalize_dat( ita_merge( ita_demosound, ita_convolve( ita_demosound, iir_ident ) ), 'allchannels', true );
test_iir_ident2 = ita_normalize_spk( ita_merge( ita_demosound, ita_convolve( ita_demosound, iir_ident ) ), 'allchannels', true );
test_iir_ident2.play


iir_zeros = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIR_Zeros.wav' );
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


ITADSPThirdOctaveFilterbankTest_IIR_Zeros = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIR_Zeros.wav' );
ITADSPThirdOctaveFilterbankTest_IIR_SomeBands = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIR_SomeBands.wav' );


ITADSPThirdOctaveFilterbankTest_IIR_Zeros.channelNames = { 'Zero' };
ITADSPThirdOctaveFilterbankTest_IIR_Zeros.pf

ITADSPThirdOctaveFilterbankTest_IIR_SomeBands.pf

%% FIR
fir_zeros = ita_read( 'ITADSPThirdOctaveFilterGeneratorTest_Zero_FIR.wav' );
fir_zeros.signalType = 'power';
fir_unity = ita_read( 'ITADSPThirdOctaveFilterGeneratorTest_Identity_FIR.wav' );
fir_unity.signalType = 'power';
fir_sb = ita_read( 'ITADSPThirdOctaveFilterGeneratorTest_SingleBands_FIR.wav' );
fir_sb.signalType = 'power';

fir_sb_unity = fir_sb.ch( 1 );
for n = 2:fir_sb.nChannels
    fir_sb_unity = fir_sb_unity + fir_sb.ch( n );
end

fir_all = ita_merge( fir_zeros, fir_unity, fir_sb );

fir_all.pf

