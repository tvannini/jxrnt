<?php
//3.1
//o2def::module("");
//o2def::folder("");
/*
o2def::prgnotes("Builds the prompt that asks the AI for a JXSQL query answering a question in natural language: the tables of the application chosen for the question, their relations, the JXSQL rules, the examples and the active concepts.

PARAMETERS
1 question (IN): the question of the user, in any language (a question not in English is also translated, through the AI caller, to choose the tables).
2 prompt (OUT): the prompt. EMPTY when no table of the application was found for the question.
3 candidate (IN, optional): the text of ONE concept entry (concept:, words:, topics:, meaning:, hint: lines) to TRY without saving it: it is treated as if it were in jxnlq_concepts_local (a local entry with the same name is left out), so the prompt is exactly the one the user will get after saving it. Used by jxnlq_teach to test a concept before Save. Nothing is written.
4 candidate_used (OUT): true when the candidate became ACTIVE for the question (its words are in it and no more specific concept replaced it). False = the prompt was built WITHOUT it, so a test with this prompt does not test the candidate.

FILES (data folder, UTF-8): jxnlq_structure, jxnlq_relations, jxnlq_topics (written by jxnlq_build), jxnlq_concepts (standard, shipped with the application), jxnlq_concepts_local (written by the Teach).
CALLED BY: jxnlq_test, jxnlq_teach.
2026-12-14 parameters 3 and 4 (Leda, T114).
2026-12-15 rule on counting and summing in the JXSQL rules.");
*/

o2def::prg("jxnlq_prompt", "do", "", __FILE__);

o2def::view('prg§_§var');
o2def::act("do");
o2def::par(1, "question", "_o2text");
o2def::par(2, "prompt", "_o2text");
o2def::par(3, "candidate", "_o2text");
o2def::par(4, "candidate_used", "_o2logical");
?>
