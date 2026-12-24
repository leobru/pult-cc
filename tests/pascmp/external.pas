(*=T-,P-,X+*)
_PROGRAM TEST;
_VAR
    I: INTEGER;
_PROCEDURE P26; EXTERNAL;
(*=E+*)
_PROCEDURE PINT;
(*=E-*)
_(
    WRITELN('РАБОТАЕТ PINT');
_);
_PROCEDURE LAD(НУ3333, АДРЕС: INTEGER);
_(
    АДРЕС := АДРЕС;
    CODE(УИ14=);
    НУ3333 := НУ3333;
    CODE(15ПВLOAD=,);
_);

_(
    WRITELN('ЗАГРУЖАЕМ SEGM НА 7 ЛИСТ С 500300');
    LAD(500300B,16000B);
    WRITELN('ЗАГРУЗИЛИ. ТЕПЕРЬ ВЫПОЛНЯЕМ Р26');
    P26;
    WRITELN('ВЫПОЛНИЛИ Р26');
    CODE(15ПВUNLOAD=,);
    WRITELN('УБРАЛИ ССЫЛКИ НА ПОСЛЕДНЮЮ ЗАГРУЖЕННУЮ ПРОГРАММУ');
_).
