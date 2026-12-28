# libAskEdit.so: the formula editor and the pictures of its formulas. np1501/notes/60-system-programs.md
APP       = libAskEdit.so
SHARED    = 1
GROUPS    = aeqdialog aedatetime askedit askeditconst nk2qtabbar extaskedit editpane mycanvas caret boxinfo \
            bbox symbolbox electronbox mathmlparsetemplet inputhandle selector fuhao symtable inputfont \
            inputcolor bracket leftbigbracket leftmiddlebracket leftsmallbracket rightbigbracket \
            rightmiddlebracket rightsmallbracket verticalbracket leftanglebracket leftceilbracket \
            leftfloorbracket rightanglebracket rightceilbracket rightfloorbracket verbarbracket \
            leftlinesquarebracket rightlinesquarebracket fline mlsub mlsublsup mlsup one1 one2 one3 one4 one5 \
            one6 radicalsign tradicalsign five1 five10 five11 five2 five3 five4 five5 five6 five7 five8 \
            five85 five9 six2 matrix bidirectionalprintingarrowhead billowline contorterect haidarc arc \
            hrafrightarrowhead hrefcircularity hrefline onedot rightarrowhead twodot compages negative1 par \
            per s1311 yuji zhenbaohan arrow atomicnucleusnucleus balance balanceharu downarrow downbalance \
            downbalanceharu electronexpression10 electronexpression2 electronexpression4 electronexpression6 \
            electronexpression8 electronicshell uparrow upbalance upbalanceharu parallelogram dmsaskedit \
            mathmlimagecreator symbolselect momi mover mrow mstyle msup mtable munder simple \
            electronexpressions replaces tagtable textparser
MOCGROUPS = aeqdialog askedit nk2qtabbar editpane mycanvas
# with exceptions, as the vendor's
OPT       = -O2 -fPIC -fno-rtti
APPINC    = -I../libNMGui
LIBS      = -lqpe -leaskimg -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/app.mk
