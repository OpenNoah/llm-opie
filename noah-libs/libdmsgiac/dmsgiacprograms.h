#ifndef DMSGIACPROGRAMS_H
#define DMSGIACPROGRAMS_H

// Two programs in Giac's language, the vendor's text to the last tab.

// dcx(constraints, target, symbol0): linear program by the two-phase simplex method. constraints: rows [a, b, type, c]
// for a*x + b*y type c (type -1, 0, 1 for <=, =, >=); target: [a, b, c]; symbol0: 1 = maximum, 0 = minimum.
// Gives [point, value, 1, value as text] or [[infinity, infinity], infinity, 2] without a solution.
#define DCX_PROGRAM \
    "dcx(MAT,LIST,symbol0):={ \t\t\t\t\t\t  " \
    "local B,LIST2,MAT_col,MAT_row,temp_coordinate,coordinate,symbol2,symbol4,temp_id,temp_list,temp,temp_var,temp_pos,c_pos,g,g_base_var,g_MAT_row,g_MAT,g_human,huanyuan,shuzhi,x,c,xx,j,m,k;\t\t\t\t\t\t  " \
    "qlabel:=1;\t\t\t\t\t\t  temp_coordinate:=makelist(0,1,4);\t\t\t\t\t\t  coordinate:=makelist(0,1,2);\t\t\t\t\t\t\t  " \
    "if(LIST[0]==0 && LIST[1]==0){\t\t\t\t\t\t  qlabel:=2;\t\t\t\t\t\t  coordinate[0]:=infinity;\t\t\t\t\t\t  " \
    "coordinate[1]:=infinity;\t\t\t\t\t\t  return(coordinate,infinity,qlabel);}MAT_col:=coldim(MAT);" \
    "MAT_row:=rowdim(MAT);\t\tif(MAT_col==0 or MAT_row==0){qlabel:=2;\t   coordinate[0]:=infinity;\t   " \
    "coordinate[1]:=infinity;\t   return(coordinate,infinity,qlabel);\t\t\t\t}\t  \t\t\tfor(j:=0;j<MAT_row;j++){\t\t\t\t" \
    "if(type(MAT[j,0])==1){\t\t\t\t\tMAT[j,0]:=exact(MAT[j,0]);\t\t\t\t}\t\t\t\tif(type(MAT[j,1])==1){\t\t\t\t\t" \
    "MAT[j,1]:=exact(MAT[j,1]);\t\t\t\t}  \t\t\tif(type(MAT[j,3])==1){\t\t\t\t\tMAT[j,3]:=exact(MAT[j,3]);\t\t\t\t}  \t\t} " \
    "shuzhi:=LIST[2];LIST2:=makelist(0,1,4);\t  LIST2[0]:=LIST[0];\t  LIST2[1]:=(-LIST[0]);\t  LIST2[2]:=LIST[1];\t  " \
    "LIST2[3]:=(-LIST[1]);\t  if(symbol0==0){LIST2:=(-LIST2);\t  }\tnew_MAT:=matrix(MAT_row,(MAT_col+2),0);\t\tfor(j:=0;" \
    "j<=MAT_row-1;j++){\t\t\tnew_MAT[j,0]:=MAT[j,0];\t\t\tnew_MAT[j,1]:=(-MAT[j,0]);\t\t\tnew_MAT[j,2]:=MAT[j,1];\t\t\t" \
    "new_MAT[j,3]:=(-MAT[j,1]);\t\t\tnew_MAT[j,4]:=MAT[j,2];\t\t\tnew_MAT[j,5]:=MAT[j,3];\t\t\t}MAT_col:=coldim(new_MAT);" \
    "MAT_row:=rowdim(new_MAT);\ttemp_id:=identity(MAT_row);\t\tfor(j:=0;j<MAT_row;j++){\t\t\t" \
    "if(new_MAT[j,MAT_col-2]>0){\t\t\t\ttemp_id[j,j]:=-1;\t\t\t}\t\t\tif(new_MAT[j,MAT_col-2]==0){\t\t\t\t" \
    "temp_id[j,j]:=0;\t\t\t}\t\t\tif(new_MAT[j,MAT_col-2]<0){\t\t\t\ttemp_id[j,j]:=1;\t\t\t}\t\t}" \
    "temp_list:=col(new_MAT,MAT_col-1);new_MAT:=delcols(new_MAT,MAT_col-2..MAT_col-1);new_MAT:=concat(new_MAT,temp_id);" \
    "new_MAT:=concat(new_MAT,tran(temp_list));\t\tMAT_col:=coldim(new_MAT); LIST2:=concat(LIST2,makelist(0,1,MAT_row));" \
    "LIST2:=append(LIST2,0);\t\tg_base_var:=makelist(x->x,1,MAT_row);\t\t\t\t\tx:=makelist(0,1,MAT_row);" \
    "B:=gaussjord(new_MAT);\t\t\t\t\t\t\ttemp:=col(B,MAT_col-1);\t\t\t\t\t\t\tsymbol2:=0;symbol4:=0;\t\tfor(j:=0;j<MAT_row;" \
    "j++){\t\t\tif(temp[j]<0){\t\t\t\tB[j]:=B[j].*(-1);\t\t\t\t}\t\t}g_human:=makelist(0,1,MAT_row);" \
    "LIST2:=concat(makelist(0,1,MAT_row),LIST2);\tg:=concat(makelist(-1,1,MAT_row),makelist(0,1,MAT_col));" \
    "g_MAT:=concat(identity(MAT_row),B);g_MAT_row:=rowdim(g_MAT);temp:=col(g_MAT,MAT_row+MAT_col-1);\t\t\t for(j:=0;" \
    "j<g_MAT_row;j++){g:=g_MAT[j]*(-g[j])+g;\t\t\t }temp_var:=g[0];temp_pos:=0;\t\t while(true){\t\t\t for(j:=1;" \
    "j<length(g)-1;j++){\t\t\t\t if(g[j]>temp_var){temp_var:=g[j];temp_pos:=j;\t\t\t\t }\t\t\t }\t\t\t " \
    "if(temp_var<=0){\t\t\t\t if(simplify(g[MAT_row+MAT_col-1])!=0){qlabel:=2;\t   coordinate[0]:=infinity;\t   " \
    "coordinate[1]:=infinity;\t   return(coordinate,infinity,qlabel);\t\t\t\t }\t\t\t\t " \
    "if(simplify(g[MAT_row+MAT_col-1])==0){\t\t\t\t\t for(j:=0;j<g_MAT_row;j++){\t\t\t\t\t\t " \
    "if(contains(g_base_var,(j+1))!=0){symbol2:=1;\t\tg_human[j]:=1;\t\t\t\t\t\t }\t\t\t\t\t }\t\t\t\t\t " \
    "if(symbol2==1){\t\t\t\t\t\t for(j:=0;j<MAT_row;j++){\t\t\t\t\t\t\t if(g_human[j]==1){\t\t\t\t\t\t\t\t for(k:=MAT_row;" \
    "k<MAT_row+MAT_col;k++){\t\t\t\t\t\t\t\t\t if(g_MAT[j,k]!=0){\t\t\t\t\t\t\t\t\t\t g_MAT[j]:=(g_MAT[j]./g_MAT[j,k]);" \
    "LIST2:=g_MAT[j].*(-LIST2[k])+LIST2;g:=g_MAT[j].*(-g[k])+g;  for(m:=0;m<MAT_row;m++){\t  if(m!=j){\t\t  " \
    "g_MAT[m]:=g_MAT[m]+g_MAT[j].*(-g_MAT[m,k]);\t  }  }  g_base_var[j]:=k+1;temp:=col(g_MAT,MAT_row+MAT_col-1);" \
    "symbol4:=1;\t\t\t\t\t\t\t\t\t }\t\t\t\t\t\t\t\t }\t\t\t\t\t\t\t\t if(symbol4==0){g_MAT:=delrows(g_MAT,j..j);\t  " \
    "g_MAT_row--;\t  for(k:=j;k>0;k--){\t\t  g_base_var[k]:=g_base_var[k-1];\t  }" \
    "g_base_var:=tail(g_base_var);\t\t\t\t\t\t\t\t\t }\t\t\t\t\t\t\t }\t\t\t\t\t\t }\t\t\t\t\t }" \
    "new_MAT:=col(g_MAT,MAT_row..(MAT_row+MAT_col-1));new_MAT:=tran(new_MAT);\t\tfor(j:=0;j<MAT_row;j++){" \
    "LIST2:=tail(LIST2);\t\t}temp:=col(new_MAT,MAT_col-1);huanyuan:=makelist(MAT_row,1,length(g_base_var));" \
    "g_base_var:=g_base_var-huanyuan;\t\t   for(j:=0;j<g_MAT_row;j++){" \
    "LIST2:=new_MAT[j].*(-LIST2[g_base_var[j]-1])+LIST2;\t\t   }temp_var:=LIST2[0];temp_pos:=0;\t\t while(true){\t\t\t " \
    "for(j:=1;j<length(LIST2)-1;j++){\t\t\t\t if(LIST2[j]>temp_var){temp_var:=LIST2[j];temp_pos:=j;\t\t\t\t }\t\t\t " \
    "}\t\t\t if(temp_var<=0){\t\t\t\t for(j:=0;j<length(g_base_var);j++){\t\t\t\t\t if(g_base_var[j]==1){\t\t\t\t\t\t " \
    "temp_coordinate[0]:=temp[j];\t\t\t\t\t }\t\t\t\t\t if(g_base_var[j]==2){\t\t\t\t\t\t " \
    "temp_coordinate[1]:=temp[j];\t\t\t\t\t }\t\t\t\t\t if(g_base_var[j]==3){\t\t\t\t\t\t " \
    "temp_coordinate[2]:=temp[j];\t\t\t\t\t }\t\t\t\t\t if(g_base_var[j]==4){\t\t\t\t\t\t " \
    "temp_coordinate[3]:=temp[j];\t\t\t\t\t }\t\t\t\t }\t\t\t\t " \
    "coordinate[0]:=temp_coordinate[0]-temp_coordinate[1];\t\t\t\t " \
    "coordinate[1]:=temp_coordinate[2]-temp_coordinate[3];\t\t\t\t if(symbol0==1){\t\t\t\t\t " \
    "return(evalf(coordinate),evalf(-LIST2[MAT_col-1]+shuzhi),qlabel,simplify(-LIST2[MAT_col-1]+shuzhi));\t\t\t\t " \
    "}\t\t\t\t return(evalf(coordinate),evalf(LIST2[MAT_col-1]+shuzhi),qlabel,simplify(LIST2[MAT_col-1]+shuzhi));\t\t\t " \
    "}\t\t\t if(max(col(new_MAT,temp_pos))<=0){qlabel:=2;\t   coordinate[0]:=infinity;\t   coordinate[1]:=infinity;\t   " \
    "return(coordinate,infinity,qlabel);\t\t\t }x:=col(new_MAT,temp_pos);c:=makelist(1000000,1,g_MAT_row);  for(j:=0;" \
    "j<g_MAT_row;j++){\t  if(x[j]>0){\t\t  c[j]:=temp[j]/x[j];\t  }  }xx:=c[0];c_pos:=0;   for(j:=1;j<g_MAT_row;j++){\t   " \
    "if(c[j]<xx){xx:=c[j];c_pos:=j;\t   }   }   new_MAT[c_pos]:=new_MAT[c_pos]./x[c_pos];" \
    "LIST2:=new_MAT[c_pos].*(-LIST2[temp_pos])+LIST2;\t  for(j:=0;j<g_MAT_row;j++){\t\t  if(j!=c_pos){\t\t\t  " \
    "new_MAT[j]:=new_MAT[j]+new_MAT[c_pos].*(-new_MAT[j,temp_pos]);\t\t  }\t  }\t  g_base_var[c_pos]:=temp_pos+1;" \
    "temp:=col(new_MAT,MAT_col-1);temp_var:=LIST2[0];temp_pos:=0;\t\t }\t\t\t\t }\t\t\t }\t\t\t " \
    "if(max(col(g_MAT,temp_pos))<=0){qlabel:=2;\t   coordinate[0]:=infinity;\t   coordinate[1]:=infinity;\t   " \
    "return(coordinate,infinity,qlabel);\t\t\t }x:=col(g_MAT,temp_pos);c:=makelist(1000000,1,g_MAT_row);  for(j:=0;" \
    "j<g_MAT_row;j++){\t  if(x[j]>0){\t\t  c[j]:=(temp[j]/x[j]);  \t  }  }xx:=c[0];c_pos:=0;   for(j:=1;j<g_MAT_row;" \
    "j++){\t   if(c[j]<xx){xx:=c[j];c_pos:=j;\t   }   }   g_MAT[c_pos]:=(g_MAT[c_pos]./x[c_pos]);" \
    "LIST2:=g_MAT[c_pos].*(-LIST2[temp_pos])+LIST2;g:=g_MAT[c_pos].*(-g[temp_pos])+g;  for(j:=0;j<g_MAT_row;j++){\t  " \
    "if(j!=c_pos){\t\t  g_MAT[j]:=g_MAT[j]+g_MAT[c_pos].*(-g_MAT[j,temp_pos]);\t  }  }  g_base_var[c_pos]:=temp_pos+1;" \
    "temp:=col(g_MAT,MAT_row+MAT_col-1);temp_var:=g[0];temp_pos:=0;\t}}:;"

// pcompose(lines): the crossings of the lines [a, b, c] (a*x + b*y = c), ordered by the angle around their centre.
// Gives [points, 0]; [lines, 1] for bad or multiple lines; [lines, 2] without a crossing.
#define PCOMPOSE_PROGRAM \
    "pcompose(M):={ \t\t\t\t\t\t" \
    "local rowM,temp_solveM,temp,m,solveM,pointN,j,k,n,xx,shunxu,temp_var,res,qlabelpoint,aver_x,aver_y,save_solveM;\t\t\t\t\t\t" \
    "qlabelpoint:=0;\t\t\t\t\t\tM:=evalf(M);\t\t\t\t\t\tif(type(M)!=7){\t\t\t\t\t\tqlabelpoint:=1;\t\t\t\t\t\t" \
    "return(M,qlabelpoint);\t\t\t\t\t\t\t}\t\t\t\t\t\trowM:=length(M);\t\t\t\t\t\tfor(j:=0;j<rowM;j++){\t\t\t\t\t\t" \
    "if(length(M[j])!=3){\t\t\t\t\t\tqlabelpoint:=1;\t\t\t\t\t\treturn(M,qlabelpoint);\t\t\t\t\t\t\t}\t\t\t\t\t\t" \
    "}\t\t\t\t\t\tfor(j:=0;j<rowM;j++){\t\t\t\t\t\tfor(k:=j+1;k<rowM;k++){\t\t\t\t\t\t" \
    "if(M[j,0]/M[k,0]==M[j,1]/M[k,1] && M[j,0]/M[k,0]==M[j,2]/M[k,2]){\t\t\t\t\t\tqlabelpoint:=1;\t\t\t\t\t\t" \
    "return(M,qlabelpoint);\t\t\t\t\t\t\t}\t\t\t\t\t\t}\t\t\t\t\t\t}temp_solveM:=matrix(comb(rowM,2),2,0);m:=0;  for(j:=0;" \
    "j<rowM-1;j++){\t  for(k:=j+1;k<rowM;k++){\t  " \
    "temp:=solve([M[j,0]*x1+M[j,1]*y1=M[j,2],M[k,0]*x1+M[k,1]*y1=M[k,2]],[x1,y1]);\t if(length(temp)==0){\t\t " \
    "temp_solveM[m]:=[infinity,infinity];\t }\t else\t {\t if(type((temp[0])[0])==7){\t " \
    "temp_solveM[m,0]:=((temp[0])[0])[0];\t}\t else{\t temp_solveM[m,0]:=((temp[0])[0]);\t }\t " \
    "if(type((temp[0])[1])==7){\t temp_solveM[m,1]:=((temp[0])[1])[0];\t }\t else{\t temp_solveM[m,1]:=((temp[0])[1]);\t " \
    "}\t }\t m++;\t  }  }pointN:=0;\t   for(j:=0;j<length(temp_solveM);j++){\t\t   if(temp_solveM[j,0]!=infinity){\t\t\t   " \
    "pointN++;\t\t\t\t   }\t   }\t   if(pointN==0){qlabelpoint:=2;\t\t\treturn(M,qlabelpoint);\t\t\t   }\t" \
    "solveM:=matrix(pointN,2,0);n:=0;  for(j:=0;j<length(temp_solveM);j++){\t  if(temp_solveM[j,0]!=infinity){\t\t  " \
    "solveM[n]:=temp_solveM[j];\t\t  n++;\t  }  }\t  aver_x := 0;aver_y := 0;\t\t\tfor(j:=0;j<pointN;j++){" \
    "aver_x := aver_x + solveM[j,0];aver_y := aver_y + solveM[j,1];\t\t\t}\t\t\taver_x:=aver_x/pointN;\t\t\t" \
    "aver_y:=aver_y/pointN;save_solveM := solveM;\t\t\tfor(j:=0;j<pointN;j++){\t\t\t\t" \
    "solveM[j] := solveM[j] - [aver_x,aver_y];\t\t\t}arg_solveM:=makelist(0,1,pointN);\t\t   for(j:=0;j<pointN;" \
    "j++){\t\t\t   arg_solveM[j]:=evalf(arg(solveM[j,0]+solveM[j,1]*i));\t\t\t   }xx:=matrix(pointN,2,0);   for(j:=0;" \
    "j<pointN;j++){\t   xx[j,0]:=arg_solveM[j];\t   xx[j,1]:=j;\t   }   for(j:=0;j<pointN-1;j++){\t   for(k:=j+1;k<pointN;" \
    "k++){\t\t   if(xx[k,0]<xx[j,0]){temp_var:=xx[j];\t\t xx[j]:=xx[k];\t\t xx[k]:=temp_var;\t\t   }\t   }   }" \
    "shunxu:=col(xx,1);res:=matrix(pointN,2,0);\tfor(j:=0;j<pointN;j++){\t\tres[j]:=save_solveM[shunxu[j]];\t}\t" \
    "return(evalf(res),qlabelpoint);\t  }:;"

#endif
