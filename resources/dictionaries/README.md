# Bundled spell-check dictionaries

These word lists are compiled into Eddora through `resources.qrc` so spell
checking works offline without system dictionaries or network access.

- `en.txt` — extracted from [`dwyl/english-words`](https://github.com/dwyl/english-words)
  (`words_alpha.txt`, 370,105 lowercase words), released under the Unlicense.
  See `en-UNLICENSE.txt`.
- `ar.txt` — derived from the Hunspell Arabic dictionary in
  [`LibreOffice/dictionaries`](https://github.com/LibreOffice/dictionaries/tree/master/ar)
  (`ar.dic`, Ayaspell / Mohamed Kebdani and Taha Zerrouki): entries were
  reduced to their stems, stripped of Hunspell flags and comments, normalised
  for diacritics/tatweel/alef variants, and sorted. The dictionary is
  tri-licensed GPL-2.0 / LGPL-2.1 / MPL-1.1; see `ar-COPYING.txt` and
  `ar-AUTHORS.txt`.
