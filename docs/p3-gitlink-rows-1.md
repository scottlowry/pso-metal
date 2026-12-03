# P3-GITLINK-ROWS-1 — 8369a016f (pso-metal gitlink era-pin) census

**Lane:** R4 (easy) — pso-metal gitlink-rows census, wave 20261201/20261202. HARD CAP 25 min, ZERO-BUILD, read-only.

**Scope:** every occurrence of the era-pin `8369a016f` (full `8369a016f5f2ca900945c77e2c43a31989e13975` or 8-char `8369a016`) at `HEAD`, across `docs/`, `host/`, `*.mk`, `scripts/`.

**Method:** `git grep -n --color=never -E '8369a016' HEAD -- 'docs/' 'host/' '*.mk' 'scripts/'` — machine counts. STALE = row asserts a behind-count, pin-vs-tip, or era file line-cite (any such row shifts on a pin bump). HOLDS = pin-held / gitlink-untouched / discipline / verify rows.

**Write-step HEAD:** `8ab7cfd42447e0721e689f2d528feb5a8edfcc14` (re-resolved same-turn).


| # | file | line | kind | STALE/HOLDS |
|---|------|------|------|-------------|

| 1 | `docs/HALT-20261130.md` | 4 | prose | HOLDS |

| 2 | `docs/STATUS.md` | 46 | verify-row | HOLDS |

| 3 | `docs/p3-285flip-1.md` | 6 | prose | HOLDS |

| 4 | `docs/p3-285flip-1.md` | 8 | law-cite | HOLDS |

| 5 | `docs/p3-285flip-1.md` | 45 | prose | HOLDS |

| 6 | `docs/p3-285flip-1.md` | 83 | prose | STALE |

| 7 | `docs/p3-285flip-1.md` | 99 | prose | STALE |

| 8 | `docs/p3-285flip-1.md` | 143 | law-cite | HOLDS |

| 9 | `docs/p3-285flip-1.md` | 232 | recipe | HOLDS |

| 10 | `docs/p3-285flip-1.md` | 244 | recipe | HOLDS |

| 11 | `docs/p3-286flip-1.md` | 6 | prose | HOLDS |

| 12 | `docs/p3-286flip-1.md` | 15 | verify-row | HOLDS |

| 13 | `docs/p3-286flip-1.md` | 45 | prose | HOLDS |

| 14 | `docs/p3-286flip-1.md` | 74 | prose | STALE |

| 15 | `docs/p3-286flip-1.md` | 122 | prose | HOLDS |

| 16 | `docs/p3-286flip-1.md` | 131 | prose | HOLDS |

| 17 | `docs/p3-286flip-1.md` | 139 | law-cite | STALE |

| 18 | `docs/p3-286flip-1.md` | 149 | prose | STALE |

| 19 | `docs/p3-286flip-1.md` | 326 | prose | HOLDS |

| 20 | `docs/p3-286flip-1.md` | 339 | law-cite | HOLDS |

| 21 | `docs/p3-286flip-1.md` | 355 | recipe | HOLDS |

| 22 | `docs/p3-432-delta-1.md` | 1 | verify-row | HOLDS |

| 23 | `docs/p3-432-delta-1.md` | 3 | verify-row | STALE |

| 24 | `docs/p3-432-delta-1.md` | 11 | verify-row | STALE |

| 25 | `docs/p3-432-delta-1.md` | 15 | prose | STALE |

| 26 | `docs/p3-432-delta-1.md` | 19 | prose | STALE |

| 27 | `docs/p3-432-delta-1.md` | 48 | recipe | HOLDS |

| 28 | `docs/p3-432-delta-1.md` | 58 | prose | STALE |

| 29 | `docs/p3-432-delta-1.md` | 59 | prose | STALE |

| 30 | `docs/p3-432-delta-1.md` | 60 | verify-row | STALE |

| 31 | `docs/p3-432-delta-1.md` | 68 | verify-row | STALE |

| 32 | `docs/p3-432-delta-1.md` | 75 | verify-row | HOLDS |

| 33 | `docs/p3-432-delta-1.md` | 82 | verify-row | STALE |

| 34 | `docs/p3-432-delta-1.md` | 83 | verify-row | STALE |

| 35 | `docs/p3-432-delta-1.md` | 87 | verify-row | STALE |

| 36 | `docs/p3-432-delta-1.md` | 91 | verify-row | STALE |

| 37 | `docs/p3-432-delta-1.md` | 97 | verify-row | STALE |

| 38 | `docs/p3-432-delta-1.md` | 133 | law-cite | STALE |

| 39 | `docs/p3-432-delta-1.md` | 147 | verify-row | HOLDS |

| 40 | `docs/p3-432-prescreen-1.md` | 7 | verify-row | HOLDS |

| 41 | `docs/p3-432-prescreen-1.md` | 84 | law-cite | HOLDS |

| 42 | `docs/p3-432-sym-impact-1.md` | 1 | verify-row | HOLDS |

| 43 | `docs/p3-432-sym-impact-1.md` | 3 | verify-row | HOLDS |

| 44 | `docs/p3-432-sym-impact-1.md` | 8 | recipe | HOLDS |

| 45 | `docs/p3-432-sym-impact-1.md` | 44 | verify-row | HOLDS |

| 46 | `docs/p3-432-sym-impact-1.md` | 46 | verify-row | STALE |

| 47 | `docs/p3-432-sym-impact-1.md` | 77 | verify-row | HOLDS |

| 48 | `docs/p3-433-census-1.md` | 5 | verify-row | HOLDS |

| 49 | `docs/p3-433-census-1.md` | 12 | verify-row | HOLDS |

| 50 | `docs/p3-433-census-1.md` | 18 | verify-row | STALE |

| 51 | `docs/p3-433-census-1.md` | 168 | verify-row | HOLDS |

| 52 | `docs/p3-433-census-1.md` | 269 | verify-row | HOLDS |

| 53 | `docs/p3-433-census-1.md` | 270 | verify-row | STALE |

| 54 | `docs/p3-433-census-1.md` | 274 | verify-row | HOLDS |

| 55 | `docs/p3-a2-titlecheck-1.md` | 5 | verify-row | HOLDS |

| 56 | `docs/p3-a3-discriminators-1.md` | 8 | prose | HOLDS |

| 57 | `docs/p3-a3-discriminators-1.md` | 179 | law-cite | HOLDS |

| 58 | `docs/p3-a3-fix-1.md` | 28 | verify-row | HOLDS |

| 59 | `docs/p3-a3-pair-1.md` | 10 | prose | HOLDS |

| 60 | `docs/p3-a3-pair-1.md` | 84 | prose | HOLDS |

| 61 | `docs/p3-a3-scenes-1.md` | 9 | prose | HOLDS |

| 62 | `docs/p3-a3fix-absolutes-1.md` | 3 | verify-row | HOLDS |

| 63 | `docs/p3-a3fix-absolutes-1.md` | 34 | verify-row | HOLDS |

| 64 | `docs/p3-a3fix-arm-1.md` | 13 | prose | HOLDS |

| 65 | `docs/p3-a3fix-arm-1.md` | 30 | verify-row | HOLDS |

| 66 | `docs/p3-a3fix-arm-1.md` | 31 | verify-row | HOLDS |

| 67 | `docs/p3-a3fix-consolidate-1.md` | 5 | recipe | HOLDS |

| 68 | `docs/p3-a3fix-consolidate-1.md` | 49 | verify-row | HOLDS |

| 69 | `docs/p3-a3fix-consolidate-1.md` | 79 | verify-row | HOLDS |

| 70 | `docs/p3-a3fix-consolidate-1.md` | 80 | verify-row | HOLDS |

| 71 | `docs/p3-title-naming-evidence-1.md` | 9 | verify-row | HOLDS |

| 72 | `docs/p3-title-naming-evidence-1.md` | 30 | verify-row | STALE |

| 73 | `docs/p3-title-naming-evidence-1.md` | 31 | verify-row | STALE |

| 74 | `docs/p3-title-naming-evidence-1.md` | 32 | verify-row | STALE |

| 75 | `docs/p3-title-naming-evidence-1.md` | 37 | verify-row | STALE |

| 76 | `docs/p3-title-naming-evidence-1.md` | 40 | verify-row | STALE |

| 77 | `docs/p3-title-naming-evidence-1.md` | 44 | verify-row | STALE |

| 78 | `docs/p3-title-naming-evidence-1.md` | 49 | verify-row | STALE |

| 79 | `docs/p3-title-naming-evidence-1.md` | 54 | verify-row | STALE |

| 80 | `docs/p3-title-naming-evidence-1.md` | 63 | verify-row | STALE |

| 81 | `docs/p3-title-naming-evidence-1.md` | 64 | verify-row | STALE |

| 82 | `docs/p3-title-naming-evidence-1.md` | 65 | verify-row | STALE |

| 83 | `docs/p3-title-naming-evidence-1.md` | 71 | verify-row | HOLDS |

| 84 | `docs/p3-title-queue-census-1.md` | 6 | law-cite | HOLDS |

| 85 | `docs/p3-title-queue-census-1.md` | 22 | verify-row | HOLDS |

| 86 | `docs/p3-title-queue-census-1.md` | 59 | verify-row | HOLDS |

| 87 | `docs/p3-title-queue-census-1.md` | 85 | recipe | HOLDS |

| 88 | `docs/p3-title-queue-census-1.md` | 109 | prose | HOLDS |

| 89 | `docs/p3-title-subject-precheck-1.md` | 3 | verify-row | HOLDS |

| 90 | `docs/p3-upstream-prescreen-1.md` | 5 | prose | HOLDS |

| 91 | `docs/p3-upstream-prescreen-1.md` | 28 | verify-row | STALE |

| 92 | `docs/p3-upstream-prescreen-1.md` | 42 | verify-row | STALE |

| 93 | `docs/p3-waiver-audit-1.md` | 11 | verify-row | HOLDS |

| 94 | `docs/p3-waiver-audit-1.md` | 178 | verify-row | HOLDS |

| 95 | `docs/p3-waiver-audit-1.md` | 195 | prose | HOLDS |

| 96 | `docs/p3-wake-cards-45-1.md` | 3 | verify-row | HOLDS |

| 97 | `docs/p3-wake-cards-45-1.md` | 39 | verify-row | HOLDS |

| 98 | `docs/p3-wake-cards-45-1.md` | 75 | verify-row | HOLDS |

| 99 | `docs/p3-wake-cards-45-1.md` | 114 | verify-row | HOLDS |

| 100 | `docs/p3-wake-cards-45-1.md` | 145 | verify-row | HOLDS |

| 101 | `docs/p3-wake-cards-45-1.md` | 180 | prose | HOLDS |

| 102 | `docs/p3-wake-cards-45-1.md` | 189 | verify-row | STALE |

| 103 | `docs/p3-wake-cards-45-1.md` | 213 | prose | STALE |

| 104 | `docs/p3-wake-cards-8-13.md` | 3 | verify-row | HOLDS |

| 105 | `docs/p3-wake-cards-8-13.md` | 5 | verify-row | HOLDS |

| 106 | `docs/p3-wake-cards-8-13.md` | 31 | verify-row | HOLDS |

| 107 | `docs/p3-wake-cards-8-13.md` | 34 | verify-row | HOLDS |

| 108 | `docs/p3-wake-cards-8-13.md` | 55 | verify-row | HOLDS |

| 109 | `docs/p3-wake-cards-8-13.md` | 57 | verify-row | HOLDS |

| 110 | `docs/p3-wake-cards-8-13.md` | 75 | verify-row | HOLDS |

| 111 | `docs/p3-wake-cards-8-13.md` | 81 | verify-row | HOLDS |

| 112 | `docs/p3-wake-cards-8-13.md` | 84 | verify-row | STALE |

| 113 | `docs/p3-wake-cards-8-13.md` | 106 | verify-row | HOLDS |

| 114 | `docs/p3-wake-cards-8-13.md` | 108 | verify-row | STALE |

| 115 | `docs/p3-wake-cards-8-13.md` | 127 | verify-row | HOLDS |

| 116 | `docs/p3-wake-cards-8-13.md` | 133 | verify-row | HOLDS |

| 117 | `docs/p3-wake-cards-8-13.md` | 150 | prose | STALE |

| 118 | `docs/p3-wake-cards-8-13.md` | 168 | verify-row | STALE |

| 119 | `docs/p3-wake-pack-1.md` | 13 | prose | HOLDS |

| 120 | `docs/p3-wake-pack-1.md` | 87 | verify-row | HOLDS |

| 121 | `docs/p3-wake-pack-1.md` | 152 | verify-row | HOLDS |

| 122 | `docs/p3-wake-pack-1.md` | 162 | verify-row | HOLDS |

| 123 | `docs/p3-wake-pack-1.md` | 187 | verify-row | HOLDS |

| 124 | `docs/p3-wake-pack-1.md` | 189 | verify-row | HOLDS |

| 125 | `docs/p3-wake-pack-1.md` | 225 | verify-row | HOLDS |

| 126 | `docs/p3-wake-pack-1.md` | 230 | verify-row | HOLDS |

| 127 | `docs/p3-wake-pack-1.md` | 252 | verify-row | HOLDS |

| 128 | `docs/p3-wake-pack-1.md` | 261 | verify-row | HOLDS |

| 129 | `docs/p3-wake-pack-1.md` | 300 | verify-row | HOLDS |

| 130 | `docs/p3-wake-pack-1.md` | 328 | verify-row | HOLDS |

| 131 | `docs/p3-wake-pack-1.md` | 334 | verify-row | HOLDS |

| 132 | `docs/p3-wake-pack-1.md` | 335 | verify-row | STALE |

| 133 | `docs/p3-wake-pack-1.md` | 386 | recipe | HOLDS |

| 134 | `docs/p3-wake-pack-1.md` | 396 | verify-row | HOLDS |

| 135 | `docs/p3-wake-pack-1.md` | 401 | verify-row | HOLDS |

| 136 | `docs/p3-wake-pack-1.md` | 405 | verify-row | HOLDS |

| 137 | `docs/p3-wake-pack-1.md` | 409 | verify-row | HOLDS |

| 138 | `docs/p3-wake-pack-1.md` | 438 | verify-row | HOLDS |

| 139 | `docs/p3-wake-pack-1.md` | 464 | verify-row | HOLDS |

| 140 | `docs/p3-wakepack-97-stamp-1.md` | 9 | verify-row | HOLDS |

| 141 | `docs/p3-wakepack-97-stamp-1.md` | 10 | law-cite | HOLDS |

| 142 | `docs/p3-wakepack-97-stamp-1.md` | 27 | verify-row | HOLDS |

| 143 | `docs/p3-wakepack-97-stamp-1.md` | 138 | verify-row | HOLDS |

| 144 | `docs/p3-wakepack-97-stamp-1.md` | 143 | prose | HOLDS |

| 145 | `docs/p3-wakepack-97-stamp-1.md` | 204 | prose | HOLDS |

| 146 | `docs/p3-wave-errata-1.md` | 9 | verify-row | HOLDS |

| 147 | `docs/p3-wave-errata-1.md` | 10 | prose | HOLDS |

| 148 | `docs/p3-wave-errata-1.md` | 42 | prose | HOLDS |

| 149 | `docs/p3-wave-errata-1.md` | 62 | prose | HOLDS |

| 150 | `docs/p3-wave-errata-1.md` | 88 | prose | HOLDS |

| 151 | `docs/p3-wave-errata-1.md` | 108 | prose | HOLDS |

| 152 | `docs/p3-wave-errata-1.md` | 223 | prose | HOLDS |

| 153 | `docs/p3-wave5-audit-1.md` | 3 | verify-row | HOLDS |

| 154 | `docs/p3-wave5-audit-1.md` | 5 | prose | HOLDS |

| 155 | `docs/p3-wave5-audit-1.md` | 78 | law-cite | HOLDS |

| 156 | `host/bringup/gen_ladder6_slices.py` | 86 | prose | STALE |

| 157 | `host/bringup/gen_ladder6_slices.py` | 93 | prose | HOLDS |

| 158 | `host/bringup/gen_ladder6_slices.py` | 130 | prose | HOLDS |

| 159 | `host/bringup/gen_ladder9_trial.py` | 191 | prose | STALE |

| 160 | `host/bringup/hg3_heap_supply.cpp` | 6 | prose | HOLDS |

| 161 | `host/bringup/hg3_heap_supply.cpp` | 43 | prose | HOLDS |

| 162 | `host/bringup/hg3_trial_seam.cpp` | 64 | prose | HOLDS |

| 163 | `host/bringup/hg3_trial_seam.cpp` | 76 | recipe | STALE |

| 164 | `host/bringup/hg3_trial_seam.cpp` | 263 | prose | STALE |

| 165 | `host/bringup/hg3_walk_seam.cpp` | 62 | prose | HOLDS |

| 166 | `host/bringup/include/dolphin/mtx.h` | 2 | prose | STALE |

| 167 | `host/bringup/include/dolphin/mtx/GeoTypes.h` | 12 | prose | STALE |

| 168 | `host/bringup/include/ladder3_quest_prelude.h` | 28 | prose | HOLDS |

| 169 | `host/bringup/include/ladder6_tex_prelude.h` | 73 | prose | HOLDS |

| 170 | `host/bringup/include/ladder6_tex_prelude.h` | 106 | prose | HOLDS |

| 171 | `host/bringup/include/ladder7_run_prelude.h` | 336 | prose | STALE |

| 172 | `host/bringup/include/ladder9_trial_prelude.h` | 100 | prose | STALE |

| 173 | `host/bringup/include/ladder9_trial_prelude.h` | 155 | prose | HOLDS |

| 174 | `host/bringup/include/ladder9_trial_prelude.h` | 193 | prose | STALE |

| 175 | `host/bringup/ladder7_seam.cpp` | 185 | prose | STALE |

| 176 | `host/bringup/ladder7_test.cpp` | 285 | prose | STALE |

| 177 | `host/gx/dl/ladder6_logo_prelude.h` | 28 | verify-row | STALE |

| 178 | `host/gx/vi_branch.mk` | 25 | prose | HOLDS |

| 179 | `host/gx/vi_branch_driver.c` | 4 | prose | HOLDS |

| 180 | `host/gx/vi_branch_driver.c` | 42 | verify-row | STALE |

| 181 | `host/gx/vi_era_harness.h` | 4 | prose | HOLDS |

| 182 | `host/gx/vi_era_harness.h` | 49 | law-cite | STALE |

| 183 | `host/gx/vi_era_harness.h` | 94 | recipe | HOLDS |

| 184 | `host/gx/vi_slice_manifest.txt` | 1 | recipe | HOLDS |

| 185 | `host/input/gen_input_pump.py` | 221 | prose | HOLDS |

| 186 | `host/input/include/pso_input.h` | 69 | prose | STALE |

| 187 | `host/input/input.mk` | 25 | prose | STALE |

| 188 | `host/input/input_slices.sha256` | 1 | prose | HOLDS |


## TOTALS

- **Total rows:** 188
- **STALE rows (would shift on bump):** 58
- **HOLDS rows (pin-held / gitlink-untouched / discipline):** 130
- **By kind:** verify-row 102, prose 64, law-cite 11, recipe 11

Claims==stat: docs/p3-gitlink-rows-1.md (1 file).