select fname in *.pdf;
do 
echo you picked $fname \($REPLY\)
break;
done
