%% ITADSPThirdOctaveFilterbankTest evaluation Matlab script

% Loads the results of different filterbank implementations from the test ITADSPThirdOctaveFilterbankTest
% Requires ITA Toolbox, see http://ita-toolbox.org

% We use energy/power signal types as the impulse responses will give
% appropriate results of flat spectrum after filtering (a la insertion loss)

%% FIR spline interpolation linear phase
fir_zeros = ita_read( 'ITADSPThirdOctaveFilterbankTest_FIRSplineLinearPhase_Zeros.wav' );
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


%% JSON import
json_zeros = load_result_from_json_file( 'ZeroSpectrum.json' );
json_ident = load_result_from_json_file( 'IdentitySpectrum.json' );
json_hp = load_result_from_json_file( 'HighPassSpectrum.json' );
json_sb = load_result_from_json_file( 'SomeBandsSpectrum.json' );
json_refl = load_result_from_json_file( 'ReflectedSpectrum.json' );
json_dir = load_result_from_json_file( 'DirectivitySpectrum.json' );
json_diffr = load_result_from_json_file( 'DiffractionSpectrum.json' );

%% Plots
cn = { 'Original input spectrum', 'FIR Spline-Interpolation Linear-Phase', 'IIR Burg Design Algorithm', 'IIR BiQuad filterbank structure' };

if 0
    cp_zeros = ita_merge( fir_zeros, iir_burg_zeros, iir_bq_zeros );
    cp_zeros.signalType = 'energy';
    cp_zeros_r = ita_spk2frequencybands( cp_zeros );
    json_zero_r = cp_zeros_r.ch(1);
    json_zero_r.freqData = json_zeros.freqData;
    cp_zeros_r = ita_merge( json_zero_r, cp_zeros_r );
    cp_zeros_r.channelNames = cn;
    cp_zeros_r.pf
    title( 'Zero spectrum' )
end

if 0
    cp_ident = ita_merge( fir_unity, iir_burg_unity, iir_bq_unity );
    cp_ident.signalType = 'energy';
    cp_ident_r = ita_spk2frequencybands( cp_ident );
    json_zero_r = cp_ident_r.ch(1);
    json_zero_r.freqData = json_ident.freqData;
    cp_ident_r = ita_merge( json_zero_r, cp_ident_r );
    cp_ident_r.channelNames = cn;
    cp_ident_r.pf
    title( 'Identity / unity spectrum' )
end

if 0
    cp_sb = ita_merge( fir_sb, iir_burg_sb, iir_bq_sb );
    cp_sb.signalType = 'energy';
    cp_sb_r = ita_spk2frequencybands( cp_sb );
    json_sb_r = cp_sb_r.ch(1);
    json_sb_r.freqData = json_sb.freqData;
    cp_sb_r = ita_merge( json_sb_r, cp_sb_r );
    cp_sb_r.channelNames = cn;
    cp_sb_r.pf
    title( 'Some bands spectrum' )
end

if 0
    cp_hp = ita_merge( fir_hp, iir_burg_hp, iir_bq_hp );
    cp_hp.signalType = 'energy';
    cp_hp_r = ita_spk2frequencybands( cp_hp );
    json_hp_r = cp_hp_r.ch(1);
    json_hp_r.freqData = json_hp.freqData;
    cp_hp_r = ita_merge( json_hp_r, cp_hp_r );
    cp_hp_r.channelNames = cn;
    cp_hp_r.pf
    title( 'High-pass spectrum' )
end


if 1
    cp_dir = ita_merge( fir_dir, iir_burg_dir, iir_bq_dir );
    cp_dir.signalType = 'energy';
    cp_dir_r = ita_spk2frequencybands( cp_dir );
    json_dir_r = cp_dir_r.ch(1);
    json_dir_r.freqData = json_dir.freqData;
    cp_dir_r = ita_merge( json_dir_r, cp_dir_r );
    cp_dir_r.channelNames = cn;
    cp_dir_r.pf
    title( 'Directivity spectrum' )
end




%% Helper functions

function ita_result_t = load_result_from_json_file( file_path )

json_t = jsondecode( fileread( file_path ) );
ita_result_t = itaResult();
ita_result_t.domain = 'freq';

fn = fields( json_t.spectrum );
ita_result_t.freqVector = zeros( numel( fn ), 1 );
ita_result_t.freqData = zeros( numel( fn ), 1 );

for n = 1:numel( fn )
    ita_result_t.freqVector( n ) = json_t.spectrum.( fn{ n } ).center_frequency;
    ita_result_t.freqData( n ) = json_t.spectrum.( fn{ n } ).value;
end

end
