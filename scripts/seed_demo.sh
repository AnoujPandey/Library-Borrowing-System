#!/bin/sh

set -e
umask 077

demo="${1:-build/demo}"

mkdir -p build
mkdir "$demo"
mkdir "$demo/data"

# Calculate due dates
today=$(( $(date +%s) / 86400 ))
due=$((today + 14))
overdue=$((today - 3))

# Create demo accounts
cat > "$demo/data/users.txt" <<'EOF'
ADMIN|1|Library Admin|admin|admin123|0|0
MEMBER|101|Test Member|member|member123|0|0
MEMBER|102|Regular Reader|reader|reader123|4|0
MEMBER|103|Test Student|student|student123|0|0
EOF

# Create demo library items
cat > "$demo/data/items.txt" <<EOF
BOOK|1|Clean Code|1|-1|-1|Robert C. Martin
BOOK|2|The Alchemist|1|-1|-1|Paulo Coelho
BOOK|3|Harry Potter|1|-1|-1|J.K. Rowling
BOOK|4|Atomic Habits|0|102|$due|James Clear
MAGAZINE|5|National Geographic|1|-1|-1|12
MAGAZINE|6|TIME|1|-1|-1|25
MAGAZINE|7|Scientific American|0|103|$overdue|8
EBOOK|8|C++ Programming|1|-1|-1|Bjarne Stroustrup|PDF|12.5
EBOOK|9|Object Oriented Programming|1|-1|-1|Demo Author|EPUB|8.4
EBOOK|10|Data Structures and Algorithms|1|-1|-1|Demo Author|PDF|15.6
EOF

echo "Seed data created successfully."
echo "Accounts: 4"
echo "Library items: 10"
echo "Location: $demo/data"
