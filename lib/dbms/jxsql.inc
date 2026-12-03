<?php

/**
 * Janox SQL
 * PHP7/8
 *
 *
 * This file is part of Janox.
 *
 * Janox is free software; you can redistribute it and/or modify it under the
 * terms of the GNU Lesser General Public License as published by the Free
 * Software Foundation; either version 3 of the License, or (at your option)
 * any later version.
 *
 * Janox is distributed in the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
 * details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 *
 *
 * This script defines Janox SQL Parser class and related functions.
 * JXSQL is used to write portable (engine-independent) SQL code.
 *
 *
 * @name      jxsql
 * @package   janox/dbms/jxsql.inc
 * @version   3.1
 * @copyright Tommaso Vannini (tvannini@janox.it) 2007-2026
 * @author    Tommaso Vannini (tvannini@janox.it)
 */


/**
* Parses JXSQL code and returns SQL command to execute for specific database engine
*
*/
class JXSQLparser {

    public    $dbengine              = 'sqlite3';
    protected $databasename          = '';
    protected $dbserver              = '';
    protected $db_phys_name          = '';
    protected $qualifier_o           = '"';
    protected $qualifier_c           = '"';
    protected $fully_qualify_columns = false;
    protected $tab_qprefix           = '';
    protected $aliases               = array();

    protected $JXTAB                 = 'JXTAB';
    protected $JXCOL                 = 'JXCOL';
    protected $JXCONCAT              = 'JXCONCAT';
    protected $JXDATEDIFF            = 'JXDATEDIFF';
    protected $JXDATEADD             = 'JXDATEADD';
    protected $JXSUBSTRING           = 'JXSUBSTRING';


    public function __construct($dbname, $fq_columns = false) {

        if (o2db_name($dbname) === false) {
            throw new o2_exception('Unknown database <i>'.$dbname.'</i>'.
                                   ' for parsing JXSQL code',
                                   o2error_UNKNOWNDBSERVER);
            return false;
            }
        $this->databasename          = $dbname;
        $this->dbserver              = o2db_server($dbname);
        $this->dbengine              = o2dbs_engine($this->dbserver);
        $this->db_phys_name          = o2db_name($dbname);
        $this->qualifier_o           = constant("o2_".$this->dbengine."_o");
        $this->qualifier_c           = constant("o2_".$this->dbengine."_c");
        $this->fully_qualify_columns = $fq_columns;
        $this->tab_qprefix           = o2db_qprefix($dbname);

        }


    /**
     * Return TRUE if string $str ends with string $endsWith.
     *
     * @param  string $str
     * @param  string $endsWith
     * @return boolean
     */
    private function endsWith($str, $endsWith) {

        if (trim($str) === '') {
            return false;
            }
        else {
            return substr(strtolower($str), -strlen($endsWith)) === strtolower($endsWith);
            }

        }


    /**
     * Parse JXSQL command: translates the JXSQL functions of one stage into the SQL
     * of the engine in use:
     *    stage 1 = JXTAB
     *    stage 2 = JXCOL
     *    stage 3 = the others (JXCONCAT, JXDATEDIFF, JXDATEADD, JXSUBSTRING).
     *
     * @param  string  $sql     JXSQL code
     * @param  integer $stage   Stage to run: 1, 2 or 3
     * @return string           Code with the functions of the stage translated
     *                          (NULL if $sql is empty)
     */
    public function parseSQL($sql, $stage) {

        $sres    = null;
        $c       = 0;
        $len     = strlen($sql);
        $ch      = null;
        $sql_buf = '';
        // ______________________________________ Parse command character by character ___
        while ($c < $len) {
            // _________________________________________________________ Get character ___
            $ch = $sql[$c];
            // _________________________________________________ Check for parenthesis ___
            if ($ch == '(') {
                $jxsql_function = null;
                // ___________ Check if the parenthesis is related to a JXSQL function ___
                if ($stage == 1 && $this->endsWith($sql_buf, $this->JXTAB)) {
                    $jxsql_function = $this->JXTAB;
                    }
                elseif ($stage == 2 && $this->endsWith($sql_buf, $this->JXCOL)) {
                    $jxsql_function = $this->JXCOL;
                    }
                elseif ($stage == 3 && $this->endsWith($sql_buf, $this->JXCONCAT)) {
                    $jxsql_function = $this->JXCONCAT;
                    }
                elseif ($stage == 3 && $this->endsWith($sql_buf, $this->JXDATEDIFF)) {
                    $jxsql_function = $this->JXDATEDIFF;
                    }
                elseif ($stage == 3 && $this->endsWith($sql_buf, $this->JXDATEADD)) {
                    $jxsql_function = $this->JXDATEADD;
                    }
                elseif ($stage == 3 && $this->endsWith($sql_buf, $this->JXSUBSTRING)) {
                    $jxsql_function = $this->JXSUBSTRING;
                    }
                // ___________________________________________ If JXSQL function found ___
                if ($jxsql_function != null) {
                    $func_len = strlen($jxsql_function);
                    // _______________ Append buffer contents minus JX function length ___
                    $sres    .= substr($sql_buf, 0, (strlen($sql_buf) - $func_len));
                    // _________________________ Find corresponding closed parenthesis ___
                    $end_par  = $this->find_corresponding_parenthesis($sql, $c);
                    // ____ If closed parenthesis was found (so command properly ends) ___
                    if ($end_par > 0) {
                        // _________________ Calculate JXSQL function start and length ___
                        $start_pos      = $c - $func_len;
                        $length         = $end_par - $start_pos + 1;
                        // ___________________________________ Get JXSQL function call ___
                        $jx_sql_command = strtolower(substr($sql, $start_pos, $length));
                        // ____________________________________ Execute JXSQL function ___
                        switch ($jxsql_function) {
                            case $this->JXTAB:
                                $sres.= $this->replace_JXTAB($jx_sql_command);
                                break;
                            case $this->JXCOL:
                                $sres.= $this->replace_JXCOL($jx_sql_command);
                                break;
                            case $this->JXCONCAT:
                                $sres.= $this->replace_JXCONCAT($jx_sql_command);
                                break;
                            case $this->JXDATEDIFF:
                                $sres.= $this->replace_JXDATEDIFF($jx_sql_command);
                                break;
                            case $this->JXDATEADD:
                                $sres.= $this->replace_JXDATEADD($jx_sql_command);
                                break;
                            case $this->JXSUBSTRING:
                                $sres.= $this->replace_JXSUBSTRING($jx_sql_command);
                                break;
                            }
                        // __________________________ Resuming from closed parenthesis ___
                        $c = $end_par;
                        }
                    else {
                        $sres.= '--MISSING_CLOSE_PARENTHESIS--';
                        }
                    }
                // If not a JXSQL function related parenthesis then empty buffer and go on
                else {
                    $sres.= $sql_buf.'(';
                    }
                $sql_buf = '';
                }
            else {
                $sql_buf.= $ch;
                }
            $c++;
            }
        if (strlen($sql_buf) > 0) {
            $sres.= $sql_buf;
            }
        return $sres;

        }


    /**
     * Find corresponding parenthesis starting from "startpos" position.
     * Any other parenthesis in the middle will be skipped, also the ones inside quoted
     * texts, as in JXCONCAT(a, ' (', b, ')').
     *
     * @param  string  $mystr      Text to search in
     * @param  integer $startpos   Position of the open parenthesis in $mystr
     * @return integer             Position of the corresponding close parenthesis,
     *                             0 if it is missing
     */
    private function find_corresponding_parenthesis($mystr, $startpos) {

        $c         = $startpos + 1;
        $ch        = '';
        $open_pars = 0;
        $in_text   = false;
        $ret       = 0;
        $len       = strlen($mystr);
        while ($c < $len) {
            // _________________________________________________________ Get character ___
            $ch = $mystr[$c];
            // ___ A quote opens or closes a text (a doubled quote closes and reopens) ___
            if ($ch == "'") {
                $in_text = !$in_text;
                }
            // __________________ If there is another open parenthesis (not in a text) ___
            elseif (!$in_text && $ch == '(') {
                // __________________________________________________ Up for one level ___
                $open_pars++;
                }
            // _______________________ If there is a close parenthesis (not in a text) ___
            elseif (!$in_text && $ch == ')') {
                // _______________________________________ If we are on a higher level ___
                if ($open_pars > 0) {
                    // ____________________________________________ Down for one level ___
                    $open_pars--;
                    }
                else {
                    // _____________________________________________________ We got it ___
                    $ret = $c;
                    break;
                    }
                }
            $c++;
            }
        return $ret;

        }


    /**
     * Returns the arguments of a JXSQL function call, as a list of trimmed strings.
     * A comma separates two arguments only outside parentheses and outside quoted
     * texts, so JXDATEDIFF(d, COALESCE(e, f)) has 2 arguments and
     * JXCONCAT(a, ', ', b) has 3.
     * JXSQL functions written inside the arguments are translated first.
     *
     * @param  string $sql             Whole function call, e.g. "jxconcat(a, ', ', b)"
     * @param  string $function_name   Name of the function, e.g. $this->JXCONCAT
     * @return array                   Arguments, trimmed; a call with no arguments
     *                                 gives a list with one empty string
     */
    private function split_arguments($sql, $function_name) {

        // _______________________________ Extract string in the middle of parenthesis ___
        $start_pos = strlen($function_name);
        $end_par   = $this->find_corresponding_parenthesis($sql, $start_pos);
        $inner     = substr($sql, $start_pos + 1, $end_par - $start_pos - 1);
        // _______________________ JXSQL functions inside the arguments are translated ___
        $inner     = (string) $this->parseSQL($inner, 3);
        $args      = array();
        $current   = '';
        $open_pars = 0;
        $in_text   = false;
        $len       = strlen($inner);
        for ($c = 0; $c < $len; $c++) {
            $ch = $inner[$c];
            // ___ A quote opens or closes a text (a doubled quote closes and reopens) ___
            if ($ch == "'") {
                $in_text = !$in_text;
                }
            elseif (!$in_text && $ch == '(') {
                $open_pars++;
                }
            elseif (!$in_text && $ch == ')') {
                $open_pars--;
                }
            // _________ Comma outside parentheses and texts: the argument is complete ___
            if ($ch == ',' && !$in_text && $open_pars == 0) {
                $args[]  = trim($current);
                $current = '';
                }
            else {
                $current.= $ch;
                }
            }
        $args[] = trim($current);
        return $args;

        }


    /**
     * Returns the SQL that turns a Janox date ("YYYYMMDD") into a date value of the
     * engine in use, ready for its date functions and for date arithmetic:
     *   postgres : TO_DATE(date, 'YYYYMMDD')                    -> date
     *   mssql    : CONVERT(datetime, date, 112)                 -> datetime
     *   sqlite3  : JULIANDAY('YYYY-MM-DD')                      -> number of days
     * Sqlite has no date type: its date value is the Julian day number, read by all
     * its date functions (e.g. STRFTIME); two of them subtracted give the days.
     *
     * @param  string $date   SQL expression of the date, e.g. a column or '20261203'
     * @return string         SQL expression of the engine date value, or FALSE if
     *                        the engine is not supported
     */
    private function sql_date($date) {

        switch ($this->dbengine) {
            case 'postgres':
                $ret = "TO_DATE($date, 'YYYYMMDD')";
                break;
            case 'mssql':
                $ret = "CONVERT(datetime, $date, 112)";
                break;
            case 'sqlite3':
                // _______________ Sqlite date functions read the text as "YYYY-MM-DD" ___
                $ret = "JULIANDAY(SUBSTR($date, 1, 4) || '-' || SUBSTR($date, 5, 2) || ".
                       "'-' || SUBSTR($date, 7, 2))";
                break;
            default:
                $ret = false;
            }
        return $ret;

        }


    /**
     * Replace JXSQL table name
     */
    private function replace_JXTAB($sql) {

        // _______________________________ Extract string in the middle of parenthesis ___
        preg_match('/\((.*?)\)/', $sql, $match);
        // ____________________________________ Split table name from alias if present ___
        if (strpos($match[1], ':') === false) {
            $tabname  = $match[1];
            $tabalias = '';
            }
        else {
            list($tabname, $tabalias) = explode(':', $match[1]);
            }
        // _____________________ If alias was not specified, assume same name as table ___
        if (!$tabalias) {
            $tabalias = $tabname;
            }
        // ___________ If table is defined then it is qualified by table informations  ___
        if ($real_tab_name = o2tab_is_defined($tabname)) {
            // ______________________________________________________ Store alias name ___
            $this->aliases[$tabalias] = $real_tab_name;
            // _____________________________ Table is qualified by table informations  ___
            $qname = o2tab_qname($real_tab_name);
            }
        // _________________________ Else it is qualified by JXSQL-parser informations ___
        else {
            // ______________________________________________________ Store alias name ___
            $this->aliases[$tabalias] = $tabname;
            // _______________________ Table is qualified by JXSQL-parser informations ___
            $qname = o2_gateway::qualify($this->dbengine,
                                         $this->db_phys_name,
                                         o2db_schema($this->databasename),
                                         $tabname);
            }
        return $qname.($tabname != $tabalias ? ' '.$tabalias : '');

        }


    /**
     * Replace JXSQL column name
     */
    private function replace_JXCOL($sql) {

        $sret = '';
        // _______________________________ Extract string in the middle of parenthesis ___
        preg_match('/\((.*?)\)/', $sql, $match);
        if (count($match) > 0) {
            // _____________________________________ Split table name from column name ___
            $stok = explode(':', $match[1]);
            if (count($stok) == 2) {
                // ________________________________________________________ Alias name ___
                $aliasname = $stok[0];
                // _______________________________________________ Logical column name ___
                $colname   = $stok[1];
                // _________________________________________ Get table name from alias ___
                $tabname   = $this->aliases[$aliasname];
                // __________________________________________ Get column physical name ___
                if ($colname != '*') {
                    $col_phys_name = o2field_name($tabname, $colname);
                    /**
                     * Lowercasing O2ASPID column otherwise if used with delimitators
                     * doesn't work in query execution
                     */
                    if ($col_phys_name == 'O2ASPID') {
                        $col_phys_name = 'o2aspid';
                        }
                    // ___________________________ Raise error if column was not found ___
                    elseif ($col_phys_name == '') {
                        $col_phys_name = '--WRONG-COL-NAME--';
                        }
                    $sret = (($tabname != $aliasname) || $this->fully_qualify_columns ?
                             $aliasname.'.' : '').
                            $this->qualifier_o.$col_phys_name.$this->qualifier_c;
                    }
                else {
                    $sret = $aliasname.'.*';
                    }
                }
            // ____________________ Alias is missing: simply add delimiters to content ___
            else {
                $colname = $stok[0];
                $sret    = $this->qualifier_o.$colname.$this->qualifier_c;
                }
            }
        else {
            $sret = '--PARSE_ERROR--';
            }
        return $sret;

        }


    /**
     * Replace JXCONCAT command
     *
     * Use:
     *   JXCONCAT(arg1, arg2 [, ...])
     *
     * Arguments are columns, quoted texts or expressions; commas inside parentheses
     * or quoted texts do not separate arguments, as in JXCONCAT(a, ', ', b).
     *
     * @param  string $sql   Whole function call, e.g. "jxconcat(a, ' - ', b)"
     * @return string        SQL concatenation for the engine in use, or
     *                       "--PARSE_ERROR--" if there are no arguments
     */
    private function replace_JXCONCAT($sql) {

        $concatop = '';
        if ($this->dbengine == 'mssql') {
            $concatop = '+';
            }
        elseif ($this->dbengine == 'mysql') {
            $concatop = ',';
            }
        else {
            $concatop = '||';
            }
        $sret = '';
        // ______________________ Get JXSQL function arguments (excluding parenthesis) ___
        $stok = $this->split_arguments($sql, $this->JXCONCAT);
        if ($stok !== array('')) {
            $i    = 0;
            if ($this->dbengine == 'mysql') {
                $sret = 'CONCAT';
                }
            $sret.= '(';
            $tlen = count($stok);
            while ($i < $tlen) {
                // _________________________________________________________ Get token ___
                $argval = $stok[$i];
                if ($i > 0) {
                    $sret.= ' '.$concatop.' '.$argval;
                    }
                else {
                    $sret.= $argval;
                    }
                $i++;
                }
            $sret.= ')';
            }
        else {
            $sret = '--PARSE_ERROR--';
            }
        return $sret;

        }


    /**
     * Replace JXDATEDIFF command
     *
     * Use:
     *   JXDATEDIFF(date1, date2 [, unit])                      -> default unit day
     *   JXDATEDIFF(date1, time1, date2, time2 [, unit])        -> default unit second
     *
     * Optional unit: PHP date() letter or full word (also plural), no quotes, any case:
     *   dates only   : d day, m month, y year
     *   dates + times: s second, i minute, h hour, d day
     * Dates and times are Janox standard text ("YYYYMMDD", "HHMMSS").
     * Result is negative if date2 comes before date1.
     *
     * @param  string $sql   Whole function call, e.g. "jxdatediff(d1, d2, m)"
     * @return string        SQL expression of the difference (NULL if a date is
     *                       empty), or "--PARSE_ERROR--" if the call is wrong
     */
    private function replace_JXDATEDIFF($sql) {

        // ______ Parameters: 2 or 3 = dates (+unit); 4 or 5 = dates and times (+unit) ___
        // ________________ No arguments at all give one empty argument, refused below ___
        $args = $this->split_arguments($sql, $this->JXDATEDIFF);
        $n    = count($args);
        if ($n < 2 || $n > 5) {
            return '--PARSE_ERROR--';
            }
        $with_time = ($n >= 4);
        $unit_arg  = (($n == 3 || $n == 5) ? array_pop($args) : null);
        // _____________________________________________________________ Unit and form ___
        if ($with_time) {
            $units = array('second' => 's', 'seconds' => 's', 's' => 's',
                           'minute' => 'i', 'minutes' => 'i', 'i' => 'i',
                           'hour'   => 'h', 'hours'   => 'h', 'h' => 'h',
                           'day'    => 'd', 'days'    => 'd', 'd' => 'd');
            $unit  = 's';
            }
        else {
            $units = array('day'   => 'd', 'days'   => 'd', 'd' => 'd',
                           'month' => 'm', 'months' => 'm', 'm' => 'm',
                           'year'  => 'y', 'years'  => 'y', 'y' => 'y');
            $unit  = 'd';
            }
        if ($unit_arg !== null) {
            // ________________________________ Check that unit is in the allowed list ___
            $word = strtolower($unit_arg);
            if (!isset($units[$word])) {
                return '--PARSE_ERROR--';
                }
            $unit = $units[$word];
            }
        if ($with_time) {
            list($d1, $t1, $d2, $t2) = $args;
            }
        else {
            list($d1, $d2) = $args;
            }
        $eng = $this->dbengine;
        // _______________ Number taken from a slice of a YYYYMMDD text (standard SQL) ___
        $num = function ($text, $from, $len) {
            return 'CAST(SUBSTRING('.$text.', '.$from.', '.$len.') AS INTEGER)';
            };
        // _______________ Empty dates give NULL (NULL, blank or '00000000' on a side) ___
        $empty = $d1.' IS NULL OR '.$d1." IN ('', '00000000') OR ".
                 $d2.' IS NULL OR '.$d2." IN ('', '00000000')";
        if ($unit == 'm' || $unit == 'y') {
            // _________ Months and years from the TEXT only: no engine date functions ___
            $y1 = $num($d1, 1, 4); $m1 = $num($d1, 5, 2); $dd1 = $num($d1, 7, 2);
            $y2 = $num($d2, 1, 4); $m2 = $num($d2, 5, 2); $dd2 = $num($d2, 7, 2);
            if ($unit == 'm') {
                // ________ Calendar months between, minus one if the last is not over ___
                $k    = '(('.$y2.' * 12 + '.$m2.') - ('.$y1.' * 12 + '.$m1.'))';
                $high = $dd2.' < '.$dd1;
                $low  = $dd2.' > '.$dd1;
                }
            else {
                // _______________ Same with the years, comparing month and day (MMDD) ___
                $k    = '('.$y2.' - '.$y1.')';
                $high = 'SUBSTRING('.$d2.', 5, 4) < SUBSTRING('.$d1.', 5, 4)';
                $low  = 'SUBSTRING('.$d2.', 5, 4) > SUBSTRING('.$d1.', 5, 4)';
                }
            $expr = $k.' - CASE WHEN '.$k.' > 0 AND '.$high.' THEN 1 '.
                               'WHEN '.$k.' < 0 AND '.$low.' THEN -1 ELSE 0 END';
            }
        elseif (!$with_time) {
            // ________________________________________________ Days between two dates ___
            $sd1 = $this->sql_date($d1);
            $sd2 = $this->sql_date($d2);
            switch ($eng) {
                case 'postgres':
                    $expr = "($sd2 - $sd1)";
                    break;
                case 'mssql':
                    $expr = "DATEDIFF(day, $sd1, $sd2)";
                    break;
                case 'sqlite3':
                    $expr = "CAST(ROUND($sd2 - $sd1) AS INTEGER)";
                    break;
                default:
                    return '--PARSE_ERROR--';
                }
            }
        else {
            // _______ Date and time: seconds elapsed, then whole minutes, hours, days ___
            // ______________________________________ An empty time counts as midnight ___
            $tt1 = "COALESCE(NULLIF($t1, ''), '000000')";
            $tt2 = "COALESCE(NULLIF($t2, ''), '000000')";
            switch ($eng) {
                case 'postgres':
                    // _______ No time zone: wall-clock difference, no daylight saving ___
                    $ts1 = "CAST(TO_TIMESTAMP($d1 || $tt1, 'YYYYMMDDHH24MISS') ".
                           "AS TIMESTAMP)";
                    $ts2 = "CAST(TO_TIMESTAMP($d2 || $tt2, 'YYYYMMDDHH24MISS') ".
                           "AS TIMESTAMP)";
                    $sec = "CAST(TRUNC(EXTRACT(EPOCH FROM ($ts2 - $ts1))) AS BIGINT)";
                    break;
                case 'mssql':
                    $ts1 = "CONVERT(datetime, $d1 + ' ' + ".
                           "STUFF(STUFF($tt1, 3, 0, ':'), 6, 0, ':'))";
                    $ts2 = "CONVERT(datetime, $d2 + ' ' + ".
                           "STUFF(STUFF($tt2, 3, 0, ':'), 6, 0, ':'))";
                    $sec = "DATEDIFF(second, $ts1, $ts2)";
                    break;
                case 'sqlite3':
                    $e1  = "CAST(STRFTIME('%s', SUBSTR($d1, 1, 4) || '-' || ".
                           "SUBSTR($d1, 5, 2) || '-' || SUBSTR($d1, 7, 2) || ' ' || ".
                           "SUBSTR($tt1, 1, 2) || ':' || SUBSTR($tt1, 3, 2) || ':' || ".
                           "SUBSTR($tt1, 5, 2)) AS INTEGER)";
                    $e2  = "CAST(STRFTIME('%s', SUBSTR($d2, 1, 4) || '-' || ".
                           "SUBSTR($d2, 5, 2) || '-' || SUBSTR($d2, 7, 2) || ' ' || ".
                           "SUBSTR($tt2, 1, 2) || ':' || SUBSTR($tt2, 3, 2) || ':' || ".
                           "SUBSTR($tt2, 5, 2)) AS INTEGER)";
                    $sec = "($e2 - $e1)";
                    break;
                default:
                    return '--PARSE_ERROR--';
                }
            $size = array('s' => 1, 'i' => 60, 'h' => 3600, 'd' => 86400);
            // ________ Integer division: it truncates toward zero (also on negatives) ___
            $expr = (($size[$unit] == 1) ? $sec : '('.$sec.' / '.$size[$unit].')');
            }
        return '(CASE WHEN '.$empty.' THEN NULL ELSE '.$expr.' END)';

        }


    /**
     * Replace JXDATEADD command
     *
     * Use:
     *   JXDATEADD(date, n [, unit])       -> default unit day
     *   JXDATEADD(date, time, n [, unit]) -> default unit hour
     *
     * Unit: PHP date() letter or full word (also plural), no quotes, any case:
     *   date only: d day, m month, y year
     *   date + time: s second, i minute, h hour, d day
     * Date and time are Janox standard text ("YYYYMMDD", "HHMMSS").
     * The amount n is a number or an expression, also negative; decimals are cut.
     * Result is a date ("YYYYMMDD"), or date and time together ("YYYYMMDDHHMMSS").
     * Adding months, if the day does not exist in the new month the last day of the
     * month is used (31 January plus 1 month is 28 February).
     *
     * @param  string $sql   Whole function call, e.g. "jxdateadd(d, 3, month)"
     * @return string        SQL expression of the new date (NULL if the date is
     *                       empty), or "--PARSE_ERROR--" if the call is wrong
     */
    private function replace_JXDATEADD($sql) {

        $args       = $this->split_arguments($sql, $this->JXDATEADD);
        $n          = count($args);
        $date_units = array('day'    => 'd', 'days'    => 'd', 'd' => 'd',
                            'month'  => 'm', 'months'  => 'm', 'm' => 'm',
                            'year'   => 'y', 'years'   => 'y', 'y' => 'y');
        $time_units = array('second' => 's', 'seconds' => 's', 's' => 's',
                            'minute' => 'i', 'minutes' => 'i', 'i' => 'i',
                            'hour'   => 'h', 'hours'   => 'h', 'h' => 'h',
                            'day'    => 'd', 'days'    => 'd', 'd' => 'd');
        // __________________________________________________ No argument can be empty ___
        if (in_array('', $args, true)) {
            return '--PARSE_ERROR--';
            }
        // __________ With 3 arguments, a unit as last one means that there is no time ___
        $last = strtolower(end($args));
        if ($n == 2) {
            list($date, $amount) = $args;
            $with_time = false;
            $word      = 'day';
            }
        elseif ($n == 3 && (isset($date_units[$last]) || isset($time_units[$last]))) {
            list($date, $amount, $word) = $args;
            $with_time = false;
            }
        elseif ($n == 3) {
            list($date, $time, $amount) = $args;
            $with_time = true;
            $word      = 'hour';
            }
        elseif ($n == 4) {
            list($date, $time, $amount, $word) = $args;
            $with_time = true;
            }
        else {
            return '--PARSE_ERROR--';
            }
        // ____________________________________ Check that unit is in the allowed list ___
        $units = ($with_time ? $time_units : $date_units);
        $word  = strtolower($word);
        if (!isset($units[$word])) {
            return '--PARSE_ERROR--';
            }
        $unit = $units[$word];
        $eng  = $this->dbengine;
        // ____________________ Number without decimals, as SQL (2.9 is 2, -2.9 is -2) ___
        // _________________ In Postgres a CAST rounds, so the decimals are cut before ___
        $whole = function ($number) use ($eng) {
            return (($eng == 'postgres') ? 'CAST(TRUNC('.$number.') AS BIGINT)' :
                                           'CAST(('.$number.') AS BIGINT)');
            };
        // __________________ Days or months to add to the date (one year = 12 months) ___
        $days   = null;
        $months = null;
        if ($with_time) {
            // _________ Seconds of the time from midnight, plus the amount in seconds ___
            // ______________________________________ An empty time counts as midnight ___
            $tt    = "COALESCE(NULLIF($time, ''), '000000')";
            $size  = array('s' => 1, 'i' => 60, 'h' => 3600, 'd' => 86400);
            $total = '(CAST(SUBSTRING('.$tt.', 1, 2) AS INTEGER) * 3600 + '.
                     'CAST(SUBSTRING('.$tt.', 3, 2) AS INTEGER) * 60 + '.
                     'CAST(SUBSTRING('.$tt.', 5, 2) AS INTEGER) + '.
                     $whole('('.$amount.') * '.$size[$unit]).')';
            // _____________ Seconds inside the new day (0 to 86399), also if negative ___
            $sec   = '(('.$total.' % 86400 + 86400) % 86400)';
            // ____________________ Days = whole midnights passed, forward or backward ___
            $days  = 'CAST(('.$total.' - '.$sec.') / 86400 AS INTEGER)';
            }
        elseif ($unit == 'd') {
            $days = $whole($amount);
            }
        elseif ($unit == 'm') {
            $months = $whole($amount);
            }
        else {
            $months = $whole('('.$amount.') * 12');
            }
        // __________________________________ New date, with the engine date functions ___
        $sd = $this->sql_date($date);
        switch ($eng) {
            case 'postgres':
                $step = (($months === null) ? 'CAST('.$days.' AS INTEGER)' :
                         'MAKE_INTERVAL(months => CAST('.$months.' AS INTEGER))');
                $expr = "TO_CHAR($sd + $step, 'YYYYMMDD')";
                break;
            case 'mssql':
                $part = (($months === null) ? 'day' : 'month');
                $step = (($months === null) ? $days : $months);
                $expr = "CONVERT(varchar(8), ".
                        "DATEADD($part, CAST($step AS INTEGER), $sd), 112)";
                break;
            case 'sqlite3':
                if ($months === null) {
                    $expr = "STRFTIME('%Y%m%d', $sd, $days || ' days')";
                    }
                else {
                    // _____ Sqlite would go on into the next month: from the first of ___
                    // ___ the month add the months, then the day or the last if lower ___
                    $first = "$sd, 'start of month', $months || ' months'";
                    $last  = "STRFTIME('%d', $first, '+1 month', '-1 day')";
                    $expr  = "(STRFTIME('%Y%m', $first) || ".
                             "MIN(SUBSTR($date, 7, 2), $last))";
                    }
                break;
            default:
                return '--PARSE_ERROR--';
            }
        if ($with_time) {
            // _____ Digits HHMMSS as a number, plus 1000000 to keep the leading zeros ___
            $number = '1000000 + ('.$sec.' / 3600) * 10000 + '.
                      '(('.$sec.' % 3600) / 60) * 100 + '.$sec.' % 60';
            // ________ Date text followed by the time text (7 digits minus the first) ___
            $plus   = (($eng == 'mssql') ? ' + ' : ' || ');
            $expr   = $expr.$plus.'SUBSTRING(CAST('.$number.' AS VARCHAR(7)), 2, 6)';
            }
        // _________________________ Empty dates give NULL (NULL, blank or '00000000') ___
        return '(CASE WHEN '.$date.' IS NULL OR '.$date." IN ('', '00000000') ".
               'THEN NULL ELSE '.$expr.' END)';

        }


    /**
     * *** DEPRECATED: Use standard SQL function SUBSTRING() instead ***
     *
     * Replace JXSUBSTRING command
     */
    private function replace_JXSUBSTRING($sql) {

        $sret = '';
        // _______________________________ Extract string in the middle of parenthesis ___
        $start_pos      = strlen($this->JXSUBSTRING);
        $end_par        = $this->find_corresponding_parenthesis($sql, $start_pos);
        $length         = $end_par - $start_pos + 1;
        // ______________________ Get JXSQL function arguments (excluding parenthesis) ___
        $jx_sql_command = substr($sql, $start_pos + 1, $length - 2);
        if (strlen($jx_sql_command) > 0) {
            // _______________________________________________________ Split arguments ___
            $stok       = explode(',', $jx_sql_command);
            $i          = 0;
            $index_from = 0;
            $index_to   = 0;
            // _____________________________________ SUBSTRING is used for all engines ___
            $sret       = 'SUBSTRING';
            $sret      .= '(';
            $tlen       = count($stok);
            while ($i < $tlen) {
                // _________________________________________________________ Get token ___
                $argval = $stok[$i];
                // _____________________________________ First parameter is the string ___
                if ($i == 0) {
                    $sret.= $argval;
                    }
                // _______________ Second parameter is substring index starting from 1 ___
                elseif ($i == 1) {
                    $index_from = $argval;
                    }
                elseif ($i == 2) {
                    $index_to = $argval;
                    if ($this->dbengine == 'postgres') {
                        $sret.= ' from '.$index_from.
                                ' for '.($index_to - $index_from + 1);
                        }
                    else {
                        $sret.= ','.$index_from.','.$index_to;
                        }
                    }
                $i++;
                }
            $sret.= ')';
            }
        else {
            $sret = '--PARSE_ERROR--';
            }
        return $sret;

        }

    }


/**
 * Function to parse JXSQL command to return an engine specific query.
 *
 * Parameter $fq_columns is used by runtime to fully qualify columns used in custom-where
 * expressions.
 *
 * @param  string  $dbname       Logical database to use as engine for the parser
 * @param  string  $sql          JXSQL query to parse
 * @param  boolean $fq_columns   Fully qualify columns names for custom-wheres
 * @return string
 */
function jxsql_parse($dbname, $sql, $fq_columns = false) {

    $parser = new JXSQLparser($dbname, $fq_columns);
    if (strtolower($parser->dbengine) != 'jxsdb') {
        // _________________________________________ STAGE1: parse all JXTAB functions ___
        $sql    = $parser->parseSQL($sql, 1);
        // _________________________________________ STAGE2: parse all JXCOL functions ___
        $sql    = $parser->parseSQL($sql, 2);
        // __________________________________________ STAGE3: parse other JX functions ___
        $sql    = $parser->parseSQL($sql, 3);
        }
    // _____________________________________________________________ Return parsed SQL ___
    return $sql;

    }


/**
 * Alias for function jxsql_parse()
 *
 */
function jxsql($dbname, $sql, $fq_columns = false) {

    return jxsql_parse($dbname, $sql, $fq_columns);

    }

?>
