
def encryptmessage(message, shift):
    encrypted_message = ""

    shift_amount = shift % 26

    for char in message:

        if char.isalpha():

            if char.islower():
                encrypted_message += chr(
                    (ord(char) - ord('a') + shift_amount) % 26 + ord('a')
                )

            else:
                encrypted_message += chr(
                    (ord(char) - ord('A') + shift_amount) % 26 + ord('A')
                )

        else:
            encrypted_message += char

    return encrypted_message


def decryptmessage(encrypted_message, shift):
    decrypted_message = ""

    shift_amount = shift % 26

    for char in encrypted_message:

        if char.isalpha():

            if char.islower():
                decrypted_message += chr(
                    (ord(char) - ord('a') - shift_amount) % 26 + ord('a')
                )

            else:
                decrypted_message += chr(
                    (ord(char) - ord('A') - shift_amount) % 26 + ord('A')
                )

        else:
            decrypted_message += char

    return decrypted_message


def userinput():

    while True:

        print("\n                              ")
        print("       CAESAR CIPHER")
        print("                                ")

        print("1. Encrypt a message")
        print("2. Decrypt a message")
        print("3. Exit")
        print("                                ")
        choice = input("Enter your choice: ")

        if choice == "1":

            message = input("Enter the message to encrypt: ")
            shift = int(input("Enter the shift value: "))

            result = encryptmessage(message, shift)

            print("Encrypted Message:", result)

        elif choice == "2":

            encrypted_message = input("Enter the message to decrypt: ")
            shift = int(input("Enter the shift value: "))

            result = decryptmessage(encrypted_message, shift)

            print("Decrypted Message:", result)

        elif choice == "3":

            print("Exiting the program.")
            break

        else:

            print("Invalid choice! Please enter 1, 2 or 3.")


userinput()
