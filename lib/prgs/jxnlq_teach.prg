<?php
//3.1
//o2def::module("");
//o2def::folder("");
/*
o2def::prgnotes("");
*/

o2def::prg("jxnlq_teach", "start", "", __FILE__);

o2def::view('prg§_§var');
o2def::act("close");
o2def::act("save_concept");
o2def::act("start");
o2def::act("tell");
o2def::form("main", "", False, "true", false);
o2def::par(1, "prompt", "_o2text");
o2def::par(2, "question", "_o2text");
o2def::par(3, "jxsql", "_o2text");
?>
