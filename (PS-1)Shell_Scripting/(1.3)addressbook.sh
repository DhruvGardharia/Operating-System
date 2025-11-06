#!/bin/bash
# Address Book Program using functions (Bourne Again Shell)

FILE="address.txt"

# Create file if it doesn't exist
if [ ! -f "$FILE" ]; then
    touch "$FILE"
fi

# ---------------------------
# Function: Display all records
# ---------------------------
display_records() {
    echo "-----------------------------------"
    echo " ID : Name : Phone "
    echo "-----------------------------------"
    if [ -s "$FILE" ]; then
        cat "$FILE"
    else
        echo "No records found!"
    fi
    echo "-----------------------------------"
}

# ---------------------------
# Function: Add new record
# ---------------------------
add_entry() {
    echo "Add a new record"
    read -p "Enter ID: " id
    read -p "Enter Name: " name
    read -p "Enter Phone: " phone
    
    # Check if ID already exists
    if grep -q "^$id:" "$FILE"; then
        echo "A record with this ID already exists!"
    else
        echo "$id:$name:$phone" >> "$FILE"
        echo "Record added successfully!"
    fi
}

# ---------------------------
# Function: Search record
# ---------------------------
search_entry() {
    read -p "Enter name or ID to search: " key
    result=$(grep -i "$key" "$FILE")
    
    if [ -z "$result" ]; then
        echo "No matching record found."
    else
        echo "Matching record(s):"
        echo "$result"
    fi
}

# ---------------------------
# Function: Remove or Edit record
# ---------------------------
edit_or_remove() {
    read -p "Enter ID of the record to modify: " id
    record=$(grep "^$id:" "$FILE")

    if [ -z "$record" ]; then
        echo "No record found with ID $id"
        return
    fi

    echo "Record found: $record"
    echo "1. Edit this record"
    echo "2. Delete this record"
    read -p "Enter your choice: " opt

    case $opt in
        1)
            read -p "Enter new Name: " name
            read -p "Enter new Phone: " phone
            # Replace the line with new content
            sed -i "/^$id:/c\\$id:$name:$phone" "$FILE"
            echo "Record updated successfully!"
            ;;
        2)
            # Delete the line
            sed -i "/^$id:/d" "$FILE"
            echo "Record deleted successfully!"
            ;;
        *)
            echo "Invalid choice!"
            ;;
    esac
}

# ---------------------------
# MAIN MENU LOOP
# ---------------------------
while true
do
    echo "=============================="
    echo "  ADDRESS BOOK MENU"
    echo "=============================="
    echo "1. Search Address Book"
    echo "2. Add New Entry"
    echo "3. Remove/Edit Entry"
    echo "4. Display All Records"
    echo "5. Quit"
    echo "=============================="
    read -p "Enter your choice: " choice

    case $choice in
        1) search_entry ;;
        2) add_entry ;;
        3) edit_or_remove ;;
        4) display_records ;;
        5) echo "Exiting program. Goodbye!"; exit 0 ;;
        *) echo "Invalid choice! Please enter 1–5." ;;
    esac
done
