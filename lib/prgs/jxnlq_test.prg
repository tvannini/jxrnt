<?php
//3.1
//o2def::module("");
//o2def::folder("");
/*
o2def::prgnotes("Test page of JXNLQ: a question in natural language becomes a JXSQL query, its result and its explanation in words. No parameters.

If the files written by jxnlq_build are missing, at the opening it shows a message and closes. Otherwise only the question, Send and Close are visible: the rest appears at the first Send.

SEND: with an empty question it only shows a message. Otherwise (action ask) it builds the prompt (jxnlq_prompt), calls the AI program of the application (ini parameter ai_caller), cleans the query, runs it (action run) and asks the AI to explain in words what the query asks for, without showing it the question.
RUN: runs again the query of the JXSQL field, also if changed by hand. The result (or the error) is shown in the page by jxsql_get_dataset, in the frame Actual result.
TEACH: opens jxnlq_teach with the question and the query written by the AI (not the one changed by hand), to teach a concept. Enabled only after Send: if the question is changed it is disabled until the next Send. Disabled also if the AI gave an error. It opens by itself when no table was found for the question or when the AI wrote no query.

CALLED BY: developer menu Whiz, Natural Language Querying, Test.
CALLS: jxnlq_prompt, jxsql_get_dataset, jxnlq_teach, the AI program.
2026-12-16 the result is shown in the page, jxnlq_viewer is no longer called (Leda).
2026-12-16 Teach receives the query of the AI and is enabled only after Send (Leda).
2026-12-16 new layout: titled frames, Run in the frame of the query, the AI is called Whiz (layout by Tommaso, Leda).");
*/

o2def::prg("jxnlq_test", "start", "", __FILE__);

o2def::view('prg§_§var');
o2def::act("ask");
o2def::act("teach");
o2def::act("close");
o2def::act("send");
o2def::act("run");
o2def::act("start");
o2def::form("main", "", False, "jxnlq_test_exp_44()", false);
?>
