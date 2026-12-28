// Selector: makes the box for the number of a symbol (libAskEdit.so).
#include "selector.h"
#include "symbols.h"
#include "bracket.h"
#include "compages.h"
#include "fuhao.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qregexp.h>

// RE: the leading digits of cmd are the number; `case a ... b` is an extension of gcc.
BBox *Selector::select(const QString &cmd, InputHandle *handle)
{
    BBox *box = 0;
    if (cmd.length() == 0 || cmd.find(QRegExp("\\d+")) != 0)
        return box;
    switch (cmd.toInt()) {
    case 1:
        box = new One1(handle);
        box->setMathTag(MT_SUB);
        break;
    case 2:
        box = new One2(handle);
        box->setMathTag(MT_SUP);
        break;
    case 3:
        box = new One3(handle);
        box->setMathTag(MT_SUBSUP);
        break;
    case 4:
        box = new One4(handle);
        box->setMathTag(MT_UNDER);
        break;
    case 5:
        box = new One5(handle);
        box->setMathTag(MT_OVER);
        break;
    case 6:
        box = new One6(handle);
        box->setMathTag(MT_UNDEROVER);
        break;
    case 7:
        box = new FLine(handle);
        box->setMathTag(MT_FRAC);
        break;
    case 8:
        box = new TRadicalSign(handle);
        box->setMathTag(MT_SQRT);
        break;
    case 9:
        box = new RadicalSign(handle);
        box->setMathTag(MT_ROOT);
        break;
    case 10:
        box = BBox::createStandardBox(handle);
        box->setMathTag(MT_ROW);
        break;
    case 11:
        box = BBox::createStandardBox(handle);
        box->setMathTag(MT_STYLE);
        break;
    case 12:
        box = BBox::createStandardBox(handle);
        box->setMathTag(MT_TEXT);
        break;
    case 21:
        box = new MLsub(handle);
        box->setMathTag(MT_LSUB);
        break;
    case 22:
        box = new MLsup(handle);
        box->setMathTag(MT_LSUP);
        break;
    case 23:
        box = new MLsubLsup(handle);
        box->setMathTag(MT_LSUBSUP);
        break;
    case 101:
        box = new HrefLine(handle);
        box->setMathTag(MT_OVER_LINE);
        break;
    case 102:
        box = new RightArrowhead(handle);
        box->setMathTag(MT_OVER_RARR);
        break;
    case 103:
        box = new HrafRightArrowhead(handle);
        box->setMathTag(MT_OVER_RHARU);
        break;
    case 104:
        box = new BidirectionalPrintingArrowhead(handle);
        box->setMathTag(MT_OVER_HARR);
        break;
    case 105:
        box = new HaidArc(handle);
        box->setMathTag(MT_OVER_CUB);
        break;
    case 106:
        box = new HrefCircularity(handle);
        box->setMathTag(MT_OVER_HAT);
        break;
    case 107:
        box = new BillowLine(handle);
        box->setMathTag(MT_OVER_TILDE);
        break;
    case 108:
        box = new ContortErect(handle);
        box->setMathTag(MT_PRIME);
        break;
    case 109:
        box = new OneDot(handle);
        box->setMathTag(MT_OVER_DOT);
        break;
    case 110:
        box = new TwoDot(handle);
        box->setMathTag(MT_OVER_DDOT);
        break;
    case 111:
        box = new Arc(handle);
        box->setMathTag(MT_OVER_ARC);
        break;
    case 201:
        box = Bracket::createBrackets(1, handle);
        break;
    case 202:
        box = Bracket::createBrackets(2, handle);
        break;
    case 203:
        box = Bracket::createBrackets(3, handle);
        break;
    case 204:
        box = Bracket::createBrackets(4, handle);
        break;
    case 205:
        box = Bracket::createBrackets(5, handle);
        break;
    case 206:
        box = Bracket::createBrackets(7, handle);
        break;
    case 207:
        box = Bracket::createBrackets(8, handle);
        break;
    case 208:
        box = Bracket::createBrackets(6, handle);
        break;
    case 209:
        box = Bracket::createBrackets(9, handle);
        break;
    case 301:
        box = Compages::createCircularFunction(301, handle);
        break;
    case 302:
        box = Compages::createCircularFunction(302, handle);
        break;
    case 303:
        box = Compages::createCircularFunction(303, handle);
        break;
    case 304:
        box = Compages::createCircularFunction(304, handle);
        break;
    case 305:
        box = Compages::createCircularFunction(305, handle);
        break;
    case 306:
        box = Compages::createCircularFunction(306, handle);
        break;
    case 307:
        box = Compages::createCircularFunction(307, handle);
        break;
    case 308:
        box = Compages::createCircularFunction(308, handle);
        break;
    case 309:
        box = Compages::createCircularFunction(309, handle);
        break;
    case 310:
        box = FuHao::createFuHao(handle, "0310", MS_ang);
        break;
    case 311:
        box = FuHao::createFuHao(handle, "0311", MS_angmsd);
        break;
    case 312:
        box = FuHao::createFuHao(handle, "0312", MS_angsph);
        break;
    case 401:
        box = new Five1(handle);
        box->setMathTag(MT_LIM);
        break;
    case 402:
        box = new Five2(handle);
        box->setMathTag(MT_DERIVATIVE);
        break;
    case 403:
        box = new Five3(handle);
        box->setMathTag(MT_PARTIAL_DERIVATIVE);
        break;
    case 404:
        box = new Five4(handle);
        box->setMathTag(MT_INTEGRAL);
        break;
    case 405:
        box = new Five5(handle);
        box->setMathTag(MT_DEFINITE_INTEGRAL);
        break;
    case 406:
        box = FuHao::createFuHao(handle, "0406", MS_conint);
        break;
    case 407:
        box = FuHao::createFuHao(handle, "0407", MS_Int);
        break;
    case 408:
        box = FuHao::createFuHao(handle, "0408", MS_tint);
        break;
    case 409:
        box = FuHao::createFuHao(handle, "0409", MS_infin);
        break;
    case 501:
        box = new Five6(handle);
        box->setMathTag(MT_SUM);
        break;
    case 502:
        box = new Five7(handle);
        box->setMathTag(MT_SUM_UNDER);
        break;
    case 503:
        box = new Five8(handle);
        box->setMathTag(MT_PROD);
        break;
    case 504:
        box = new Five85(handle);
        box->setMathTag(MT_PROD_UNDER);
        break;
    case 505:
        box = FuHao::createFuHao(handle, "0505", MS_DifferentialD);
        break;
    case 506:
        box = FuHao::createFuHao(handle, "0506", MS_partial);
        break;
    case 507:
        box = new Five10(handle);
        box->setMathTag(MT_NABLA);
        break;
    case 508:
        box = new Five9(handle);
        box->setMathTag(MT_NABLA_DOT);
        break;
    case 509:
        box = new Five11(handle);
        box->setMathTag(MT_NABLA_TIMES);
        break;
    case 602:
        box = new Six2(handle);
        box->setMathTag(MT_TABLE21);
        break;
    case 701:
        box = FuHao::createFuHao(handle, "0701", MS_rarr);
        break;
    case 702:
        box = FuHao::createFuHao(handle, "0702", MS_larr);
        break;
    case 703:
        box = FuHao::createFuHao(handle, "0703", MS_rArr);
        break;
    case 704:
        box = FuHao::createFuHao(handle, "0704", MS_lArr);
        break;
    case 705:
        box = FuHao::createFuHao(handle, "0705", MS_uarr);
        break;
    case 706:
        box = FuHao::createFuHao(handle, "0706", MS_darr);
        break;
    case 707:
        box = FuHao::createFuHao(handle, "0707", MS_harr);
        break;
    case 708:
        box = FuHao::createFuHao(handle, "0708", MS_hArr);
        break;
    case 709:
        box = FuHao::createFuHao(handle, "0709", MS_varr);
        break;
    case 710:
        box = FuHao::createFuHao(handle, "0710", MS_nrArr);
        break;
    case 801:
        box = FuHao::createFuHao(handle, "0801", MS_searr);
        break;
    case 802:
        box = FuHao::createFuHao(handle, "0802", MS_swarr);
        break;
    case 803:
        box = FuHao::createFuHao(handle, "0803", MS_nwarr);
        break;
    case 804:
        box = FuHao::createFuHao(handle, "0804", MS_nearr);
        break;
    case 805:
        box = FuHao::createFuHao(handle, "0805", MS_rarrhk);
        break;
    case 806:
        box = FuHao::createFuHao(handle, "0806", MS_larrhk);
        break;
    case 807:
        box = FuHao::createFuHao(handle, "0807", MS_map);
        break;
    case 808:
        box = FuHao::createFuHao(handle, "0808", MS_rharu);
        break;
    case 809:
        box = FuHao::createFuHao(handle, "0809", MS_lharu);
        break;
    case 901:
        handle->getCurrentBox()->insertKeyChar('+');
        break;
    case 902:
        handle->getCurrentBox()->insertKeyChar('-');
        break;
    case 903:
        box = FuHao::createFuHao(handle, "0903", MS_times);
        break;
    case 904:
        box = FuHao::createFuHao(handle, "0904", MS_divide);
        break;
    case 905:
        box = FuHao::createFuHao(handle, "0905", MS_sdot);
        break;
    case 906:
        box = FuHao::createFuHao(handle, "0906", MS_plusmn);
        break;
    case 907:
        box = FuHao::createFuHao(handle, "0907", MS_oplus);
        break;
    case 908:
        box = FuHao::createFuHao(handle, "0908", MS_otimes);
        break;
    case 909:
        box = new Par(handle);
        box->setMathTag(MS_par);
        break;
    case 910:
        box = FuHao::createFuHao(handle, "0910", MS_npar);
        break;
    case 911:
        box = FuHao::createFuHao(handle, "0911", MS_compfn);
        break;
    case 912:
        box = FuHao::createFuHao(handle, "0912", MS_perp);
        break;
    case 913:
        box = new Per(handle);
        box->setMathTag(MS_per);
        break;
    case 914:
        box = FuHao::createFuHao(handle, "0914", MS_s0914);
        break;
    case 915:
        box = FuHao::createFuHao(handle, "0915", MS_DegreeCelsius);
        break;
    case 916:
        box = FuHao::createFuHao(handle, "0916", MS_Bullet);
        break;
    case 1001:
        box = FuHao::createFuHao(handle, "1001", MS_lt);
        break;
    case 1002:
        box = FuHao::createFuHao(handle, "1002", MS_gt);
        break;
    case 1003:
        box = FuHao::createFuHao(handle, "1003", MS_le);
        break;
    case 1004:
        box = FuHao::createFuHao(handle, "1004", MS_ge);
        break;
    case 1005:
        box = FuHao::createFuHao(handle, "1005", MS_nlt);
        break;
    case 1006:
        box = FuHao::createFuHao(handle, "1006", MS_ngt);
        break;
    case 1007:
        box = FuHao::createFuHao(handle, "1007", MS_nle);
        break;
    case 1008:
        box = FuHao::createFuHao(handle, "1008", MS_nge);
        break;
    case 1009:
        box = FuHao::createFuHao(handle, "1009", MS_lne);
        break;
    case 1010:
        box = FuHao::createFuHao(handle, "1010", MS_gne);
        break;
    case 1101:
        handle->getCurrentBox()->insertKeyChar('=');
        break;
    case 1102:
        box = FuHao::createFuHao(handle, "1102", MS_equiv);
        break;
    case 1103:
        box = FuHao::createFuHao(handle, "1103", MS_cong);
        break;
    case 1104:
        box = FuHao::createFuHao(handle, "1104", MS_ap);
        break;
    case 1105:
        box = FuHao::createFuHao(handle, "1105", MS_sim);
        break;
    case 1106:
        box = FuHao::createFuHao(handle, "1106", MS_neq);
        break;
    case 1107:
        box = FuHao::createFuHao(handle, "1107", MS_nequiv);
        break;
    case 1108:
        box = FuHao::createFuHao(handle, "1108", MS_ncong);
        break;
    case 1109:
        box = FuHao::createFuHao(handle, "1109", MS_nap);
        break;
    case 1110:
        box = FuHao::createFuHao(handle, "1110", MS_nsim);
        break;
    case 1201:
        box = FuHao::createFuHao(handle, "1201", MS_forall);
        break;
    case 1202:
        box = FuHao::createFuHao(handle, "1202", MS_exists);
        break;
    case 1203:
        box = FuHao::createFuHao(handle, "1203", MS_nexists);
        break;
    case 1204:
        box = FuHao::createFuHao(handle, "1204", MS_not);
        break;
    case 1205:
        box = FuHao::createFuHao(handle, "1205", MS_or);
        break;
    case 1206:
        box = FuHao::createFuHao(handle, "1206", MS_and);
        break;
    case 1301:
        box = FuHao::createFuHao(handle, "1301", MS_cup);
        break;
    case 1302:
        box = FuHao::createFuHao(handle, "1302", MS_cap);
        break;
    case 1303:
        box = FuHao::createFuHao(handle, "1303", MS_sub);
        break;
    case 1304:
        box = FuHao::createFuHao(handle, "1304", MS_sube);
        break;
    case 1305:
        box = FuHao::createFuHao(handle, "1305", MS_nsub);
        break;
    case 1306:
        box = FuHao::createFuHao(handle, "1306", MS_nsube);
        break;
    case 1307:
        box = FuHao::createFuHao(handle, "1307", MS_nsupe);
        break;
    case 1308:
        box = FuHao::createFuHao(handle, "1308", MS_nsup);
        break;
    case 1309:
        box = new ZhenBaoHan(handle);
        box->setMathTag(MS_zhenbaohan);
        break;
    case 1310:
        box = FuHao::createFuHao(handle, "1310", MS_sup);
        break;
    case 1311:
        box = new S1311(handle);
        box->setMathTag(MS_s1311);
        break;
    case 1312:
        box = FuHao::createFuHao(handle, "1312", MS_supe);
        break;
    case 1401:
        box = FuHao::createFuHao(handle, "1401", MS_isin);
        break;
    case 1402:
        box = FuHao::createFuHao(handle, "1402", MS_notin);
        break;
    case 1403:
        box = FuHao::createFuHao(handle, "1403", MS_setmn);
        break;
    case 1404:
        box = FuHao::createFuHao(handle, "1404", MS_ssetmn);
        break;
    case 1405:
        box = FuHao::createFuHao(handle, "1405", MS_empty);
        break;
    case 1406:
        box = FuHao::createFuHao(handle, "1406", MS_Zopf);
        break;
    case 1407:
        box = FuHao::createFuHao(handle, "1407", MS_Ropf);
        break;
    case 1408:
        box = FuHao::createFuHao(handle, "1408", MS_Copf);
        break;
    case 1409:
        box = new YuJi(handle);
        box->setMathTag(MS_yuji);
        break;
    case 1501:
        box = FuHao::createFuHao(handle, "1501", MS_alpha);
        break;
    case 1502:
        box = FuHao::createFuHao(handle, "1502", MS_beta);
        break;
    case 1503:
        box = FuHao::createFuHao(handle, "1503", MS_gamma);
        break;
    case 1504:
        box = FuHao::createFuHao(handle, "1504", MS_delta);
        break;
    case 1505:
        box = FuHao::createFuHao(handle, "1505", MS_epsilon);
        break;
    case 1506:
        box = FuHao::createFuHao(handle, "1506", MS_zeta);
        break;
    case 1507:
        box = FuHao::createFuHao(handle, "1507", MS_eta);
        break;
    case 1508:
        box = FuHao::createFuHao(handle, "1508", MS_theta);
        break;
    case 1509:
        box = FuHao::createFuHao(handle, "1509", MS_iota);
        break;
    case 1510:
        box = FuHao::createFuHao(handle, "1510", MS_kappa);
        break;
    case 1511:
        box = FuHao::createFuHao(handle, "1511", MS_lambda);
        break;
    case 1512:
        box = FuHao::createFuHao(handle, "1512", MS_mu);
        break;
    case 1601:
        box = FuHao::createFuHao(handle, "1601", MS_nu);
        break;
    case 1602:
        box = FuHao::createFuHao(handle, "1602", MS_xi);
        break;
    case 1603:
        box = FuHao::createFuHao(handle, "1603", MS_omicron);
        break;
    case 1604:
        box = FuHao::createFuHao(handle, "1604", MS_pi);
        break;
    case 1605:
        box = FuHao::createFuHao(handle, "1605", MS_rho);
        break;
    case 1606:
        box = FuHao::createFuHao(handle, "1606", MS_sigma);
        break;
    case 1607:
        box = FuHao::createFuHao(handle, "1607", MS_tau);
        break;
    case 1608:
        box = FuHao::createFuHao(handle, "1608", MS_upsilon);
        break;
    case 1609:
        box = FuHao::createFuHao(handle, "1609", MS_phi);
        break;
    case 1610:
        box = FuHao::createFuHao(handle, "1610", MS_chi);
        break;
    case 1611:
        box = FuHao::createFuHao(handle, "1611", MS_psi);
        break;
    case 1612:
        box = FuHao::createFuHao(handle, "1612", MS_omega);
        break;
    case 1701:
        box = FuHao::createFuHao(handle, "1701", MS_Gamma);
        break;
    case 1702:
        box = FuHao::createFuHao(handle, "1702", MS_Delta);
        break;
    case 1703:
        box = FuHao::createFuHao(handle, "1703", MS_Theta);
        break;
    case 1704:
        box = FuHao::createFuHao(handle, "1704", MS_Lambda);
        break;
    case 1705:
        box = FuHao::createFuHao(handle, "1705", MS_Xi);
        break;
    case 1706:
        box = FuHao::createFuHao(handle, "1706", MS_Pi);
        break;
    case 1707:
        box = FuHao::createFuHao(handle, "1707", MS_amalg);
        break;
    case 1708:
        box = FuHao::createFuHao(handle, "1708", MS_Sigma);
        break;
    case 1709:
        box = FuHao::createFuHao(handle, "1709", MS_Upsilon);
        break;
    case 1710:
        box = FuHao::createFuHao(handle, "1710", MS_Phi);
        break;
    case 1711:
        box = FuHao::createFuHao(handle, "1711", MS_Psi);
        break;
    case 1712:
        box = FuHao::createFuHao(handle, "1712", MS_Omega);
        break;
    case 1801:
        box = new LeftSmallBracket(handle);
        break;
    case 1802:
        box = new RightSmallBracket(handle);
        break;
    case 1803:
        box = new LeftMiddleBracket(handle);
        break;
    case 1804:
        box = new RightMiddleBracket(handle);
        break;
    case 1805:
        box = new LeftBigBracket(handle);
        break;
    case 1806:
        box = new RightBigBracket(handle);
        break;
    case 1807:
        box = new VerticalBracket(handle);
        break;
    case 1901:
        box = BBox::createStandardBox(handle);
        box->insertBox(new LeftBigBracket(handle));
        box->insertBox(new Six2(handle, MT_TABLE21));
        break;
    case 1902:
        box = BBox::createStandardBox(handle);
        box->insertBox(new Six2(handle, MT_TABLE21));
        box->insertBox(new RightBigBracket(handle));
        break;
    case 1903:
        box = new Parallelogram(handle);
        box->setMathTag(MS_Parallelogram);
        break;
    case 1915:
        box = BBox::createStandardBox(handle);
        box->insertBox(new LeftBigBracket(handle));
        box->insertBox(new Matrix(handle, "06301"));
        break;
    case 1916:
        box = BBox::createStandardBox(handle);
        box->insertBox(new Matrix(handle, "06301"));
        box->insertBox(new RightBigBracket(handle));
        break;
    case 1904:
        box = FuHao::createFuHao(handle, "1904", MS_proportion);
        break;
    case 1905:
        box = FuHao::createFuHao(handle, "1905", MS_ratio);
        break;
    case 1906:
        box = FuHao::createFuHao(handle, "1906", MS_because);
        break;
    case 1907:
        box = FuHao::createFuHao(handle, "1907", MS_therefore);
        break;
    case 1908:
        box = FuHao::createFuHao(handle, "1908", MS_sun);
        break;
    case 1910:
        box = FuHao::createFuHao(handle, "1910", MS_proportonalTo);
        break;
    case 1911:
        box = FuHao::createFuHao(handle, "1911", MS_degreesSign);
        break;
    case 1912:
        box = FuHao::createFuHao(handle, "1912", MS_drharu);
        break;
    case 1913:
        box = new LeftLineSquareBracket(handle);
        break;
    case 1914:
        box = new RightLineSquareBracket(handle);
        break;
    case 2001:
        box = new AtomicNucleusnucleus(handle);
        box->setMathTag(MT_ATOMIC);
        break;
    case 2002:
        box = new ElectronicShell(handle);
        box->setMathTag(MT_ELECTRONIC);
        break;
    case 2003:
        box = new Arrow(handle);
        box->setMathTag(MT_ARROW);
        break;
    case 2004:
        box = new UpArrow(handle);
        box->setMathTag(MT_UARROW);
        break;
    case 2005:
        box = new DownArrow(handle);
        box->setMathTag(MT_DARROW);
        break;
    case 2006:
        box = new Balance(handle);
        box->setMathTag(MT_BALANCE);
        break;
    case 2007:
        box = new UpBalance(handle);
        box->setMathTag(MT_UBALANCE);
        break;
    case 2008:
        box = new DownBalance(handle);
        box->setMathTag(MT_DBALANCE);
        break;
    case 2009:
        box = new BalanceHaru(handle);
        box->setMathTag(MT_BALANCEHARU);
        break;
    case 2010:
        box = new UpBalanceHaru(handle);
        box->setMathTag(MT_UBALANCEHARU);
        break;
    case 2011:
        box = new DownBalanceHaru(handle);
        box->setMathTag(MT_DBALANCEHARU);
        break;
    case 2012:
        box = new ElectronExpression8(handle);
        box->setMathTag(MT_ELECTRON8);
        break;
    case 2013:
        box = new ElectronExpression2(handle);
        box->setMathTag(MT_ELECTRON2);
        break;
    case 2014:
        box = new ElectronExpression10(handle);
        box->setMathTag(MT_ELECTRON10);
        break;
    case 2015:
        box = new ElectronExpression4(handle);
        box->setMathTag(MT_ELECTRON4);
        break;
    case 2016:
        box = new ElectronExpression6(handle);
        box->setMathTag(MT_ELECTRON6);
        break;
    case 6101 ... 6109:
    case 6201 ... 6209:
    case 6301 ... 6309:
    case 6401 ... 6409:
    case 6501 ... 6509:
    case 6601 ... 6609:
    case 6701 ... 6709:
    case 6801 ... 6809:
    case 6901 ... 6909:
        box = new Matrix(handle, cmd);
        break;
    case 9001:
        box = new ElectronBox(handle);
        break;
    }
    return box;
}
