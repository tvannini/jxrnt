<?php
//3.1
//o2def::module("");
//o2def::folder("");
/*
o2def::prgnotes("Runs a JXSQL query (read only) and gives back its rows, an error text and, on request, the result as HTML.

PARAMETERS
1 jxsql (IN): one SELECT in JXSQL, tables as JXTAB(table:alias), fields as JXCOL(alias:field). No semicolon.
2 max_rows (IN): rows to read. Empty or 0 = AUTOMATIC: the rows that fit in one data chunk of the server (chunk size / (columns x 22 bytes)), at least 128, at most 1000. A JXCOL(alias:*) in the SELECT list gives 128.
3 rows (OUT): array 0..n-1, each row = array column name => value. Empty on error.
4 error (OUT): empty = all fine, also with 0 rows. Otherwise the reason: query refused (not a SELECT, unknown table, tables on different servers), wrong names (one line each, e.g. Unknown field X in table T (alias A), Unknown alias A), parsing or execution error followed by the native SQL.
5 html (IN/OUT, optional): pass a variable that is NOT empty to get back an HTML fragment for an HTML area control: number of rows, time, table, native SQL, or the error. Only HTML and CSS, no JavaScript. Arm it with array(1), NOT with true: the runtime writes a parameter back only if the new value is different by a loose comparison, and true equals any non-empty string, so the HTML would never come back. After the first call the variable holds the HTML, so it stays armed for the next calls. Empty the variable to stop getting the HTML.

USED BY: jxnlq_test, jxnlq_teach.
2026-12-14 created (Leda, T114).
2026-12-16 no more sorting by clicking a heading: JavaScript removed (Leda).");
*/

o2def::prg("jxsql_get_dataset", "do", "", __FILE__);

o2def::view('prg§_§var');
o2def::act("do");
o2def::par(1, "jxsql", "_o2text");
o2def::par(2, "max_rows", "_o2number");
o2def::par(3, "rows", "_o2structure");
o2def::par(4, "error", "_o2text");
o2def::par(5, "html", "_o2structure");
?>
