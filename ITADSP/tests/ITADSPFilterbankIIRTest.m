%% load
iir_io = ita_merge( ita_read( 'IIR_in.wav' ), ita_read( 'IIR_out.wav' ) );

%% prepare
iir_io_io_snipped = ita_time_crop( iir_io, [ 1 512 ], 'samples' );
iir_io_io_snipped.comment = 'IIR Bessel bandpass 8th order';
iir_io_io_snipped.channelNames = { 'Dirac signal in', 'System response signal after IIR filtering' };

%% plot
iir_io_io_snipped.pf