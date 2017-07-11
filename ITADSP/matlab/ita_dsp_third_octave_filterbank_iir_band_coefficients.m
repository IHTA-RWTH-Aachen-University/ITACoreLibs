function Hd = ita_dsp_third_octave_filterbank_iir_band_coefficients( Fs, Fc1, Fc2 )
%ITA_DSP_THIRD_OCTAVE_FILTERBANK_IIR_COEFFICIENTS Returns a discrete-time filter object.
%   Fs Sampling Frequency
%   Fc1 First Cutoff Frequency
%   Fc2 Second Cutoff Frequency

N   = 10;     % Order
h  = fdesign.bandpass('N,F3dB1,F3dB2', N, Fc1, Fc2, Fs);
Hd = design(h, 'butter');
