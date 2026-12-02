#!/bin/sh

set -e
umask 077

demo="${1:-build/demo}"

mkdir -p build
# Refuse to overwrite an existing directory or its account files.
mkdir "$demo"
mkdir "$demo/data"

# UTC day numbers match the application's 14-day loan period.
today=$(( $(date +%s) / 86400 ))
due=$((today + 14))
due7=$((today + 7))
due10=$((today + 10))
overdue=$((today - 3))
overdue5=$((today - 5))

# Format a date relative to today (GNU date or macOS BSD date).
date_at() {
    seconds=$(( (today + $1) * 86400 ))
    date -u -d "@$seconds" +%F 2>/dev/null ||
        date -u -r "$seconds" +%F
}

# Create demo accounts. All credentials are synthetic.
cat > "$demo/data/users.txt" <<'EOF'
ADMIN|1|Library Admin|admin|admin123|0|0
MEMBER|101|Test Member|member|member123|0|0
MEMBER|102|Regular Reader|reader|reader123|4|0
MEMBER|103|Test Student|student|student123|0|0
MEMBER|105|Experienced Reader|experienced|experienced123|2|1
EOF

# Preserve existing demo IDs 1-10; reserve 11-20 for live additions.
# Six books, six magazines and six ebooks.
cat > "$demo/data/items.txt" <<EOF
BOOK|1|Clean Code|1|-1|-1|Robert C. Martin
BOOK|2|The Alchemist|1|-1|-1|Paulo Coelho
BOOK|3|Harry Potter|1|-1|-1|J.K. Rowling
BOOK|4|Atomic Habits|0|102|$due|James Clear
BOOK|21|The Pragmatic Programmer|0|101|$due7|David Thomas and Andrew Hunt
BOOK|22|The Hobbit|1|-1|-1|J.R.R. Tolkien
MAGAZINE|5|National Geographic|1|-1|-1|12
MAGAZINE|6|TIME|1|-1|-1|25
MAGAZINE|7|Scientific American|0|103|$overdue|8
MAGAZINE|23|Wired|1|-1|-1|14
MAGAZINE|24|New Scientist|0|101|$due10|18
MAGAZINE|25|The Economist|1|-1|-1|22
EBOOK|8|C++ Programming|1|-1|-1|Bjarne Stroustrup|PDF|12.5
EBOOK|9|Object Oriented Programming|1|-1|-1|Demo Author|EPUB|8.4
EBOOK|10|Data Structures and Algorithms|1|-1|-1|Demo Author|PDF|15.6
EBOOK|26|Introduction to Algorithms|0|103|$overdue5|Thomas H. Cormen et al.|PDF|24.8
EBOOK|27|Design Patterns|1|-1|-1|Erich Gamma et al.|PDF|9.6
EBOOK|28|Learning Python|1|-1|-1|Mark Lutz|EPUB|18.2
EOF

# Reference-only snapshots for the presentation. The current C++ app
# reads users.txt and items.txt, not these CSV files.
{
    echo 'item_id,added_date'
    for id in 1 2 3 4 5 6 7 8 9 10 21 22 23 24 25 26 27 28
    do
        printf '%s,%s\n' "$id" "$(date_at "$(( -90 + id ))")"
    done
} > "$demo/data/inventory_dates.csv"

# Keep historical return records consistent with the seeded counters.
# Active loans use the same due days as items.txt.
loan() {
    item=$1
    member=$2
    borrowed=$3
    deadline=$((borrowed + 14))
    returned=$4
    status=$5
    returned_date=""
    if [ "$returned" != "-" ]; then
        returned_date=$(date_at "$returned")
    fi
    printf '%s,%s,%s,%s,%s,%s\n' \
        "$item" "$member" "$(date_at "$borrowed")" \
        "$(date_at "$deadline")" "$returned_date" "$status"
}

{
    echo 'item_id,member_id,borrowed_date,due_date,returned_date,status'
    # Reader has four successful on-time returns.
    loan 1 102 -55 -45 RETURNED_ON_TIME
    loan 2 102 -43 -33 RETURNED_ON_TIME
    loan 3 102 -31 -21 RETURNED_ON_TIME
    loan 8 102 -19 -9 RETURNED_ON_TIME
    # Experienced reader has two on-time returns and one late return.
    loan 5 105 -48 -39 RETURNED_ON_TIME
    loan 6 105 -36 -25 RETURNED_ON_TIME
    loan 9 105 -30 -13 RETURNED_LATE
    # Current loans: three on time and two already overdue.
    loan 4 102 0 - BORROWED
    loan 21 101 -7 - BORROWED
    loan 24 101 -4 - BORROWED
    loan 7 103 -17 - OVERDUE
    loan 26 103 -19 - OVERDUE
} > "$demo/data/loan_history.csv"

echo "Seed data created successfully."
echo "Accounts: 5"
echo "Library items: 18 (6 books, 6 magazines, 6 ebooks)"
echo "Available: 13; borrowed: 5 (including 2 overdue)"
echo "Reference snapshots: inventory_dates.csv and loan_history.csv"
echo "Location: $demo/data"
