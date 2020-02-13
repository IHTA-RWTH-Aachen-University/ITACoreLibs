%%
jet_engine_in_params = ita_read( 'ITADSP_pd_jet_engine_input_param.wav' );
%jet_engine_in_params.pt

%%
jet_engine = ita_read( 'ITADSP_pd_jet_engine_out.wav' );
jet_engine.plot_spectrogram

%%
jet_engine.play
