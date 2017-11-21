%% ITADSPThirdOctaveFilterGeneratorTest evaluation Matlab script

% Loads the FIR filters resulting from the test ITADSPThirdOctaveFilterGeneratorTest_Identity_FIR
% Requires ITA Toolbox, see http://ita-toolbox.org

ITADSPThirdOctaveFilterGeneratorTest_Identity_FIR = ita_read( 'ITADSPThirdOctaveFilterGeneratorTest_Identity_FIR.wav' );
ITADSPThirdOctaveFilterGeneratorTest_Zero_FIR = ita_read( 'ITADSPThirdOctaveFilterGeneratorTest_Zero_FIR.wav' );
ITADSPThirdOctaveFilterGeneratorTest_SingleBands_FIR = ita_read( 'ITADSPThirdOctaveFilterGeneratorTest_SingleBands_FIR.wav' );

ITADSPThirdOctaveFilterGeneratorTest_Zero_FIR.channelNames = { 'Zero' };
ITADSPThirdOctaveFilterGeneratorTest_Zero_FIR.pf

ITADSPThirdOctaveFilterGeneratorTest_Identity_FIR.channelNames = { 'Identity' };
ITADSPThirdOctaveFilterGeneratorTest_Identity_FIR.pf

ITADSPThirdOctaveFilterGeneratorTest_SingleBands_FIR.pf

