%% Absorption
absorption_ir = ita_read( 'ITADSPIIRFilterGeneratorTest_AbsorptionIR.wav' );
absorption_ir.channelNames = { 'C++ IR from spectrum generator' };
absorption_coeffs = jsondecode( fileread( 'ITADSPIIRFilterTest_AbsorptionCoeffs.json' ) );
%absorption_mags = [ 0.02, 0.02, 0.02, 0.0233333, 0.0266667, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.0333333, 0.0366667, 0.04, 0.0433333, 0.0466667, 0.05, 0.0566667, 0.0633333, 0.07, 0.07, 0.07, 0.07, 0.0733333, 0.0766667, 0.08, 0.08 ];
absorption_iir = dsp.IIRFilter;
absorption_iir.Numerator = [ absorption_coeffs.numerator.b0 0 0 0 0 ];
absorption_iir.Denominator = [ absorption_coeffs.denominator.a1 ...
                               absorption_coeffs.denominator.a2 ...
                               absorption_coeffs.denominator.a3 ...
                               absorption_coeffs.denominator.a4 ...
                               absorption_coeffs.denominator.a5 ];

absorption_ir_filtering = absorption_ir;
absorption_ir_filtering.timeData = absorption_iir( [ 1; zeros( absorption_ir_filtering.nSamples - 1, 1 ) ] );
absorption_ir_filtering.channelNames = { 'Matlab IIR response order 4' };

absorption_irs = ita_merge( absorption_ir, absorption_ir_filtering );
absorption_irs.pf


% Absorption + 3 dB
absorption_ir_3db = ita_read( 'ITADSPIIRFilterGeneratorTest_AbsorptionIR_+3dB.wav' );
absorption_ir_3db.channelNames = { 'C++ IR from spectrum generator +3dB' };
absorption_coeffs_3db = jsondecode( fileread( 'ITADSPIIRFilterTest_AbsorptionCoeffs_+3dB.json' ) );
%absorption_mags_3dB = 2 .* [ 0.02, 0.02, 0.02, 0.0233333, 0.0266667, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.0333333, 0.0366667, 0.04, 0.0433333, 0.0466667, 0.05, 0.0566667, 0.0633333, 0.07, 0.07, 0.07, 0.07, 0.0733333, 0.0766667, 0.08, 0.08 ];
absorption_iir = dsp.IIRFilter;
absorption_iir.Numerator = [ absorption_coeffs_3db.numerator.b0 0 0 0 0 ];
absorption_iir.Denominator = [ absorption_coeffs_3db.denominator.a1 ...
                               absorption_coeffs_3db.denominator.a2 ...
                               absorption_coeffs_3db.denominator.a3 ...
                               absorption_coeffs_3db.denominator.a4 ...
                               absorption_coeffs_3db.denominator.a5 ];

absorption_ir_filtering_3db = absorption_ir_3db;
absorption_ir_filtering_3db.timeData = absorption_iir( [ 1; zeros( absorption_ir_filtering_3db.nSamples - 1, 1 ) ] );
absorption_ir_filtering_3db.channelNames = { 'Matlab IIR response order 4 +3dB' };

absorption_irs_3db = ita_merge( absorption_irs, absorption_ir_3db, absorption_ir_filtering_3db );
absorption_irs_3db.pf

%% Absorption Order 10
absorption_coeffs_o10 = jsondecode( fileread( 'ITADSPIIRFilterTest_AbsorptionCoeffs_order10.json' ) );
%absorption_mags = [ 0.02, 0.02, 0.02, 0.0233333, 0.0266667, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.0333333, 0.0366667, 0.04, 0.0433333, 0.0466667, 0.05, 0.0566667, 0.0633333, 0.07, 0.07, 0.07, 0.07, 0.0733333, 0.0766667, 0.08, 0.08 ];
absorption_iir = dsp.IIRFilter;
absorption_iir.Numerator = [ absorption_coeffs_o10.numerator.b0 0 0 0 0 0 0 0 0 0 ];
absorption_iir.Denominator = [ absorption_coeffs_o10.denominator.a1 ...
                               absorption_coeffs_o10.denominator.a2 ...
                               absorption_coeffs_o10.denominator.a3 ...
                               absorption_coeffs_o10.denominator.a4 ...
                               absorption_coeffs_o10.denominator.a5 ...
                               absorption_coeffs_o10.denominator.a6 ...
                               absorption_coeffs_o10.denominator.a7 ...
                               absorption_coeffs_o10.denominator.a8 ...
                               absorption_coeffs_o10.denominator.a9 ...
                               absorption_coeffs_o10.denominator.a10 ...
                               absorption_coeffs_o10.denominator.a11 ];

absorption_ir_filtering_order10 = absorption_ir;
absorption_ir_filtering_order10.timeData = absorption_iir( [ 1; zeros( absorption_ir_filtering_order10.nSamples - 1, 1 ) ] );
absorption_ir_filtering_order10.channelNames = { 'Matlab IIR response order 10' };

absorption_irs = ita_merge( absorption_ir, absorption_ir_filtering_order10 );
absorption_irs.pf


%% Absorption Order 100
absorption_coeffs_o100 = jsondecode( fileread( 'ITADSPIIRFilterTest_AbsorptionCoeffs_order100.json' ) );
%absorption_mags = [ 0.02, 0.02, 0.02, 0.0233333, 0.0266667, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.03, 0.0333333, 0.0366667, 0.04, 0.0433333, 0.0466667, 0.05, 0.0566667, 0.0633333, 0.07, 0.07, 0.07, 0.07, 0.0733333, 0.0766667, 0.08, 0.08 ];
absorption_iir = dsp.IIRFilter;
absorption_iir.Numerator = [ absorption_coeffs_o100.numerator.b0 0 0 0 0 0 0 0 0 0 ];
absorption_iir.Denominator = zeros( 1, 100 );
for i = 1:101
    absorption_iir.Denominator( i ) = absorption_coeffs_o100.denominator.( [ 'a' num2str( i ) ] );
end
absorption_ir_filtering_order100 = absorption_ir;
absorption_ir_filtering_order100.timeData = absorption_iir( [ 1; zeros( absorption_ir_filtering_order100.nSamples - 1, 1 ) ] );
absorption_ir_filtering_order100.channelNames = { 'Matlab IIR response order 100' };

absorption_irs = ita_merge( absorption_ir, absorption_ir_filtering_order100 );
absorption_irs.pf


%% Trumpet directivity

trumpet_directivity_ir = ita_read( 'ITADSPIIRFilterGeneratorTest_TrumpetDirectivityIR.wav' );
trumpet_directivity_ir.channelNames = { 'C++ trumpet directivity IR from spectrum generator' };
trumpet_directivity_coeffs = jsondecode( fileread( 'ITADSPIIRFilterTest_TrumpetDirectivityCoeffs.json' ) );
trumpet_directivity_iir = dsp.IIRFilter;
trumpet_directivity_iir.Numerator = [ trumpet_directivity_coeffs.numerator.b0 ];
trumpet_directivity_iir.Denominator = zeros( 1, 5 );
for i = 1:5
    trumpet_directivity_iir.Denominator( i ) = trumpet_directivity_coeffs.denominator.( [ 'a' num2str( i ) ] );
end
trumpet_directivity_ir_filtering = trumpet_directivity_ir;
trumpet_directivity_ir_filtering.timeData = trumpet_directivity_iir( [ 1; zeros( trumpet_directivity_ir_filtering.nSamples - 1, 1 ) ] );
trumpet_directivity_ir_filtering.channelNames = { 'Matlab IIR response trumpet_directivity spectrum' };

trumpet_directivity_irs = ita_merge( trumpet_directivity_ir, trumpet_directivity_ir_filtering );
trumpet_directivity_irs.pf


trumpet_spectrum = [ 0.860280990600586 0.860280632972717 0.860280632972717 0.860280632972717 0.860280632972717 0.860280632972717 0.860280632972717 0.860280692577362 0.860280692577362 0.863133668899536 0.752475023269653 0.674751520156860 0.499466955661774 0.738280415534973 0.653443872928619 0.507191777229309 0.533296763896942 0.503476321697235 0.376767426729202 0.353374809026718 0.269741356372833 0.207140043377876 0.153062343597412 0.112099960446358 0.127615734934807 0.0946486070752144 0.0785422623157501 0.0600289255380631 0.0488252453505993 0.0387985333800316 0.0315645076334477 ];
trumpet_dir_r = itaResult();
trumpet_dir_r.freqVector = ita_ANSI_center_frequencies;
trumpet_dir_r.freqData = trumpet_spectrum';


%% Diffraction

diffraction_ir = ita_read( 'ITADSPIIRFilterGeneratorTest_DiffractionIR.wav' );
diffraction_ir.channelNames = { 'C++ diffraction IR from spectrum generator' };
diffraction_coeffs = jsondecode( fileread( 'ITADSPIIRFilterTest_DiffractionCoeffs.json' ) );
diffraction_iir = dsp.IIRFilter;
diffraction_iir.Numerator = [ diffraction_coeffs.numerator.b0 ];
diffraction_iir.Denominator = zeros( 1, 5 );
for i = 1:5
    diffraction_iir.Denominator( i ) = diffraction_coeffs.denominator.( [ 'a' num2str( i ) ] );
end
diffraction_ir_filtering = diffraction_ir;
diffraction_ir_filtering.timeData = diffraction_iir( [ 1; zeros( diffraction_ir_filtering.nSamples - 1, 1 ) ] );
diffraction_ir_filtering.channelNames = { 'Matlab IIR response diffraction spectrum' };

diffraction_irs = ita_merge( diffraction_ir, diffraction_ir_filtering );
diffraction_irs.pf


diffraction_spectrum = [ 0.111934553579764 0.106460935614618 0.100699704548526 0.0947001721104573 0.0890866491204974 0.0835569704783756 0.0775507540050590 0.0722382340567499 0.0670519961369095 0.0621838133597414 0.0565935658858452 0.0519303873398500 0.0473436952392266 0.0428843783633814 0.0389753239378729 0.0351914143864374 0.0315689677042525 0.0284535398945892 0.0255957249048243 0.0227266136854582 0.0203857703689526 0.0182702796747406 0.0162996829305633 0.0144787461518097 0.0129580533457382 0.0115033291355433 0.0102513560003608 0.00917063160436257 0.00820336236165088 0.00725137721071123 0.00648611579946720 ];
diffraction_r = itaResult();
diffraction_r.freqVector = ita_ANSI_center_frequencies;
diffraction_r.freqData = diffraction_spectrum';
