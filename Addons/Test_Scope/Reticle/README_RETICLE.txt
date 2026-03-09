NOTE (2026-01-04): Active reticle material now uses scope_view_ca.paa (dottritium_cross.rvmat Stage8).
If you edit scope_view_ca.png, you must reconvert to scope_view_ca.paa with TexView2/ImageToPAA.

RETICLE (thin/red)
==================
Ovaj mod sada sadrži thin/red reticle kao PNG:

  Test_Scope/Reticle/scope_view_ca.png

DayZ 3D optics u pravilu koriste .paa teksture u materijalima.
Zato JE POTREBNO konvertirati PNG -> PAA (TexView2 ili ImageToPAA):

  1) Otvori scope_view_ca.png u TexView2
  2) Save As -> scope_view_ca.paa
  3) Overwrite postojeći: Test_Scope/Reticle/scope_view_ca.paa
  4) Rebuild Test_Scope.pbo

Ako preskočiš ovaj korak, igra će i dalje koristiti stari .paa i reticle se neće promijeniti.
