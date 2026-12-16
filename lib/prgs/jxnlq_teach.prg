<?php
//3.1
//o2def::module("");
//o2def::folder("");
/*
o2def::prgnotes("Dialogue between the user and the LLM to TEACH a concept to JXNLQ when a question gave a wrong result or no query: the LLM asks what is missing and writes an entry (concept, words, topics, meaning, hint) that Save entry appends to jxnlq_concepts_local (data folder).

PARAMETERS
1 prompt (IN): the prompt used for the question (its tables are what the LLM sees).
2 question (IN): the question of the user.
3 jxsql (IN): the way of working. A query = the user corrects its result (its rows are shown at once on the right). Empty = no table was found. Text without a query = the AI could not write one (its own words).

TEST BEFORE SAVE (2026-12-14, T114): every entry written by the LLM is tried at once on the question (action test_concept: jxnlq_prompt with the candidate, AI caller, jxsql_get_dataset). The result appears on the right. Save entry is enabled ONLY if the candidate became active and its query ran without errors (0 rows is fine: the user judges). If the test fails the entry is discarded and the LLM speaks first (action after_test), says why and asks one question with concrete choices. Its three-question limit starts again.

FORM: two columns, the dialogue and the message on the left, the result of the test on the right.
CALLED BY: jxnlq_test.
FORM (layout by Tommaso): titled frames, the dialogue is an htmlarea shown as a chat (exp 42: bubbles, escaped text, last message in view).
SCOPE: a concept is the meaning of one word, valid in every question. Period, totals, groupings of the question stay out of it (never asked, never written).
LANGUAGE: with each entry the LLM writes the lines summary, passed and failed in the language of the user. They are shown instead of the English texts and are never saved.
TWO ENDINGS (way query): an entry (a word was not understood) or the question rewritten (only the form was misread, e.g. sum for count): it is tried too, nothing to save.
2026-12-14 test before save, two columns, user lines (Leda, T114).
2026-12-15 question rewritten, bold.");
*/

o2def::prg("jxnlq_teach", "start", "", __FILE__);

o2def::view('prg§_§var');
o2def::act("after_test");
o2def::act("close");
o2def::act("save_concept");
o2def::act("start");
o2def::act("tell");
o2def::act("test_concept");
o2def::form("main", "", False, "true", false);
o2def::par(1, "prompt", "_o2text");
o2def::par(2, "question", "_o2text");
o2def::par(3, "jxsql", "_o2text");

?>
