P3-VERIFY-TICK-2 (easy-tier mechanical verify tick; commands + raw outputs; resume intake)

1. git log --format=%s | grep -c '^P3-T2-SEAT-1' -> 1
2. git log --format=%s | grep -c '^P3-T3-SEAT-1' -> 0
3. git log --format=%s | grep -c '^P3-BRANDKNOB-LAND-1' -> 0
4. git log --format=%s | grep -c '^P3-T6A-LAND-1' -> 0
5. git log --format=%s | grep -c '^P3-T4-SYNTH-1' -> 0
6. git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED' -> 1
7. git ls-tree HEAD external/pso-decomp | cut -c17-24 -> 69a016f5
8. git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8 -> 93f0e5fa
9. git status --porcelain -- host/ | wc -l | tr -d ' ' -> 6
10. git log --format=%s | grep -c '^P3-RC-RESEAT-2' -> 1
