#!/bin/bash
> report.txt
> errors.log
total=0; dups=0; backed=0
declare -A hashes
for f in submissions/*; do
    if [ -f "$f" ]; then
        total=$((total+1))
        h=$(md5sum "$f" | awk '{print $1}')
        if [ -n "${hashes[$h]}" ]; then
            echo "Duplicate: $f" 2>> errors.log
            dups=$((dups+1))
        else
            hashes[$h]="$f"
            cp "$f" backup/ 2>> errors.log
            backed=$((backed+1))
        fi
    fi
done
echo "Processed: $total" > report.txt
echo "Duplicates: $dups" >> report.txt
echo "Backed up: $backed" >> report.txt
