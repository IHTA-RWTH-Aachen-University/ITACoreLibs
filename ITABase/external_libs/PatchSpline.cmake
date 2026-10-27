# Avoid colliding with <cmath>'s
# float overloads. Rename declarations, definitions and calls together;
file (READ "${spline_path}" spline_code)
string (REPLACE double float spline_code "${spline_code}")
foreach (spline_helper fmin fmax)
	string (REGEX REPLACE "(^|[^A-Za-z0-9_])${spline_helper}([^A-Za-z0-9_]|$)"
		"\\1ita_spline_${spline_helper}\\2" spline_code "${spline_code}")
endforeach ()

# Some upstream headers omit these helpers; C++ requires declarations before
# their first use in spline.c, which is compiled as C++ in ITABase.
if (spline_path MATCHES "spline[.]h$")
	foreach (spline_helper fmin fmax)
		if (NOT spline_code MATCHES "float[ \t\r\n]+ita_spline_${spline_helper}[ \t\r\n]*\\(")
			string (APPEND spline_code "\nfloat ita_spline_${spline_helper} ( float x, float y );\n")
		endif ()
	endforeach ()
endif ()
file (WRITE "${spline_path}" "${spline_code}")
