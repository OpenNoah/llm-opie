// Vendor translation unit 1: NMFileView, NMFileBrowser and NMFileItem were
// compiled as ONE object in the vendor build (as in Opie's filebrowser.cpp):
// their functions interleave in the binary (0x40e2e0 up to NMFileView::paste
// at 0x424184; e.g.
// NMFileItem::key at 0x4117dc sits between NMFileView::copy and ::cut).
// g++ 4.1 register-allocation and scheduling tie-breaks depend on the whole
// translation unit, so the classes are kept in their own files but compiled
// together here, in this order.
#include "nmfileview.cpp"
#include "nmfilebrowser.cpp"
#include "nmfileitem.cpp"
