# sdzs (史地政生搜学): search and study of the packages for history, geography, politics and biology.
APP       = sdzs
NK2SRC    = ../nk2public/src
# The NK2 framework in the state a little older than HandBookcase's
NK2EARLY  = ../nk2public/early
vpath %.cpp $(NK2EARLY) $(NK2SRC)
vpath %.h   $(NK2EARLY) $(NK2SRC)
GROUPS    = ekqdialog nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog \
            nk2config nk2searchfiledialog nk2spinbox nk2waitdialog mytoolbar \
            kpspixmap main kpsmainwindow progressdialog selectpkg myqiconviewitem ekqmsgwindow \
            checkout nk2qinfowindow nk2qtestwindow nk2chelpwindow
MOCGROUPS = ekqdialog nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog \
            nk2searchfiledialog nk2spinbox nk2waitdialog mytoolbar \
            kpsmainwindow progressdialog selectpkg ekqmsgwindow \
            nk2qinfowindow nk2qtestwindow nk2chelpwindow
APPINC    = -DNK2_EARLY -I. -I../nk2public/early -I../nk2public/src
LIBS      = -lqpe -lprecise -lsqlite -leaskimg -lfreetype -lqte -lstdc++ -lm -lgcc_s -lpthread -lc -ldl
include ../app.mk
