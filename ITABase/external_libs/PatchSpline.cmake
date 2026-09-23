# Avoid colliding with <cmath>'s
# float overloads. Rename declarations, definitions and calls together;
file (READ "${spline_path}" spline_code)
string (REPLACE double float spline_code "${spline_code}")
foreach (spline_helper fmin fmax)
	string (REGEX REPLACE "(^|[^A-Za-z0-9_])${spline_helper}([^A-Za-z0-9_]|$)"
		"\\1ita_spline_${spline_helper}\\2" spline_code "${spline_code}")
endforeach ()
file (WRITE "${spline_path}" "${spline_code}")
