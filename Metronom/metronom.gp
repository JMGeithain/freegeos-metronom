##############################################################################
#
#  PROJEKT:   Metronom 1.1.4 fuer FreeGEOS
#  DATEI:     metronom.gp  -  Geode-Parameter fuer den GLUE-Linker
#
##############################################################################

name     metronom.app
longname "Metronom"

# Kennung METR mit eigener Hersteller-ID 16506 (Programm und Icon)
tokenchars "METR"
tokenid    16506

type   appl, process, single
class  MProcessClass
appobj MApp

heapspace 3000
stack     4000

library geos
library ui
library ansic
library sound

resource AppResource  ui-object
resource Interface    ui-object
# Das Metronomfeld laeuft im UI-Thread: Der Prozess-Thread spielt die
# Klaenge (kann kurz blockieren), das Pendel schwingt trotzdem weiter.
resource Content      ui-object
resource ICONRESOURCE ui-object
resource StringsUI    lmem read-only shared
resource SoundMech    lmem read-only shared
resource SoundHolz    lmem read-only shared
resource SoundElek    lmem read-only shared
resource DrawCode     code read-only shared
resource SoundCode    code read-only shared

export MContentClass
export MMetroClass
