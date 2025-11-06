#!/bin/bash
# Address Book Script

FILE="address.txt"   # File to store records

# Create file if it doesn't exist
if [ ! -f $FILE ]; then
    touch $FILE
fi

while true
do
    echo "----------------------------"
    echo " ADDRESS BOOK MENU "
    echo "----------------------------"
    echo "1. Search Address Book"
    echo "2. Add an Address Book Entry"
    echo "3. Remove an Address Book Entry"
    echo "4. Quit"
    echo "5. Sort Address Book by Last Name"
    echo "----------------------------"
    read -p "Select your choice: " choice

    case $choice in
        1)
            # Search entry
            read -p "Enter name or ID to search: " key
            result=$(grep -i "$key" $FILE)
            if [ -z "$result" ]; then
                echo "Record not found!"
            else
                echo "Record(s) found:"
                echo "$result"
            fi
            ;;
        
        2)
            # Add entry
            read -p "Enter ID: " id
            read -p "Enter Name: " name
            read -p "Enter Phone: " phone

            # Append to file
            echo "$id;$name;$phone" >> $FILE
            echo "Record added successfully!"
            ;;

        3)
            # Remove entry
            read -p "Enter name or ID to remove: " key
            grep -v "$key" $FILE > temp.txt && mv temp.txt $FILE
            echo "Record removed (if it existed)."
            ;;

        4)
            echo "Exiting Address Book. Goodbye!"
            exit 0
            ;;

        5)
            # Sort by Last Name
            echo "Sorting Address Book by Last Name..."
            awk -F';' '{ 
                n=$2; 
                split(n,a," "); 
                ln=a[length(a)]; 
                print ln ";" $0 
            }' $FILE | sort -t';' -k1,1 | cut -d';' -f2- 
            ;;

        *)
            echo "Invalid choice! Please select between 1-5."
            ;;
    esac
done
