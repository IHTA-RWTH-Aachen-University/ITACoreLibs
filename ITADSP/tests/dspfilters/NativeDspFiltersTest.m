%% Manual filters at 1kHz

IR_LP_1kHz = ita_read( 'NativeDspFiltersTest_IR_LP_1kHz.wav' );
IR_HP_1kHz = ita_read( 'NativeDspFiltersTest_IR_HP_1kHz.wav' );
IR_BP_1kHz = ita_read( 'NativeDspFiltersTest_IR_BP_1kHz.wav' );

IR_manual_filters_1kHz = ita_merge( IR_LP_1kHz, IR_HP_1kHz, IR_BP_1kHz );
IR_manual_filters_1kHz.channelNames = { 'Low pass 1kHz', 'High pass 1kHz', 'Band pass 1kHz and bandwidth 707Hz' };

%IR_manual_filters_1kHz.pf


%% Tribands

IR_Triband_Low = ita_read( 'NativeDspFiltersTest_IR_Triband_Low.wav' );
IR_Triband_Mid = ita_read( 'NativeDspFiltersTest_IR_Triband_Mid.wav' );
IR_Triband_High = ita_read( 'NativeDspFiltersTest_IR_Triband_High.wav' );

IR_Triband = ita_merge( IR_Triband_Low, IR_Triband_Mid, IR_Triband_High );
IR_Triband = ita_merge( IR_Triband, IR_Triband.sum );
IR_Triband.channelNames = { 'Low pass 250kHz cutoff', ...
    'Band pass 1kHz bandwidth 3.75kHz', ...
    'High pass 4kHz cutoff', ...
    'Triband identity (sum)' };

IR_Triband.pf
