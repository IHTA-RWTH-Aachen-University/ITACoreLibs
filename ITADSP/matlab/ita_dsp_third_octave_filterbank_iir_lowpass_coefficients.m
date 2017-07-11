function Hd = ita_dsp_third_octave_filterbank_iir_lowpass_coefficients( Fs, Fc )
%ITA_DSP_THIRD_OCTAVE_FILTERBANK_IIR_COEFFICIENTS Returns a discrete-time filter object.
%   Fs Sampling Frequency
%   Fc Cutoff Frequency

N   = 10;     % Order
h  = fdesign.lowpass( 'N,F3dB', N, Fc, Fs );
Hd = design( h, 'butter' );
