%% ITADSPThirdOctaveFilterbankTest evaluation Matlab script

% Loads the results of filterbanks from the test ITADSPThirdOctaveFilterbankTest
% Requires ITA Toolbox, see http://ita-toolbox.org

ITADSPThirdOctaveFilterbankTest_IIR_Identity = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIR_Identity.wav' );
ITADSPThirdOctaveFilterbankTest_IIR_Zeros = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIR_Zeros.wav' );
ITADSPThirdOctaveFilterbankTest_IIR_SomeBands = ita_read( 'ITADSPThirdOctaveFilterbankTest_IIR_SomeBands.wav' );

ITADSPThirdOctaveFilterbankTest_IIR_Identity.channelNames = { 'Identity' };
ITADSPThirdOctaveFilterbankTest_IIR_Identity.pf

ITADSPThirdOctaveFilterbankTest_IIR_Zeros.channelNames = { 'Zero' };
ITADSPThirdOctaveFilterbankTest_IIR_Zeros.pf

ITADSPThirdOctaveFilterbankTest_IIR_SomeBands.pf
