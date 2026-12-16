<?php
//3.1
//o2def::module("");
//o2def::folder("");
/*
o2def::prgnotes("Model of the program that calls the LLM (Claude Code command line, Ollama, services with the OpenAI protocol).

The runtime never calls it: an application names its own program in the ini parameter ai_caller.

It is here only as a model: copy it to the application, change it for its needs and name the copy in ai_caller (never with tools/).

Parameters: prompt (input), answer and error (output).

2026-12-14 no developer log lines any more (Tommaso: the console covered the buttons and said nothing useful). Only the warnings of the Claude command go to warning.log (Leda, T114).");
*/

o2def::prg("jxnlq_llm", "do", "", __FILE__);

o2def::view('prg§_§var');
o2def::act("do");
o2def::par(1, "prompt", "_o2text");
o2def::par(2, "answer", "_o2text");
o2def::par(3, "error", "_o2text");
?>
