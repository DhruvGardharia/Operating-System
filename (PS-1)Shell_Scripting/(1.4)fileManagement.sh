#!/bin/bash
# File Management Program using functions

# ---------------------------------
# Function: Test if file exists
# ---------------------------------
test_file() {
    read -p "Enter filename to test: " filename
    if [ -f "$filename" ]; then
        echo "✅ File '$filename' exists."
    else
        echo "❌ File '$filename' does NOT exist."
    fi
}

# ---------------------------------
# Function: Read a file
# ---------------------------------
read_file() {
    read -p "Enter filename to read: " filename
    if [ -f "$filename" ]; then
        echo "----- Contents of $filename -----"
        cat "$filename"
        echo "--------------------------------"
    else
        echo "❌ File '$filename' does not exist."
    fi
}

# ---------------------------------
# Function: Delete a file
# ---------------------------------
delete_file() {
    read -p "Enter filename to delete: " filename
    if [ -f "$filename" ]; then
        rm "$filename"
        echo "🗑️  File '$filename' deleted successfully."
    else
        echo "❌ File '$filename' does not exist."
    fi
}

# ---------------------------------
# Function: Display list of files
# ---------------------------------
list_files() {
    echo "📂 Files in current directory:"
    ls -l
}

# ---------------------------------
# MAIN MENU
# ---------------------------------
while true
do
    echo "=============================="
    echo "   FILE MANAGEMENT MENU"
    echo "=============================="
    echo "1. Test if File Exists"
    echo "2. Read a File"
    echo "3. Delete a File"
    echo "4. Display List of Files"
    echo "5. Quit"
    echo "=============================="
    read -p "Enter your choice: " choice

    case $choice in
        1) test_file ;;
        2) read_file ;;
        3) delete_file ;;
        4) list_files ;;
        5) echo "Exiting program. Goodbye!"; exit 0 ;;
        *) echo "Invalid choice! Please select 1–5." ;;
    esac
    echo
done
