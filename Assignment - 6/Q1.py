# Experiment 6 - Apply AES Algorithm for Practical Applications
# Author: Ashish Bhambure | WCE Sangli | LY CSE

from Crypto.Cipher import AES
from Crypto.Random import get_random_bytes
import base64


def encrypt_message(key, plaintext):
    cipher = AES.new(key, AES.MODE_GCM)
    
    ciphertext, tag = cipher.encrypt_and_digest(plaintext.encode())
    
    return {
        'nonce': base64.b64encode(cipher.nonce).decode(),
        'ciphertext': base64.b64encode(ciphertext).decode(),
        'tag': base64.b64encode(tag).decode()
    }


def decrypt_message(key, enc_data):
    nonce = base64.b64decode(enc_data['nonce'])
    ciphertext = base64.b64decode(enc_data['ciphertext'])
    tag = base64.b64decode(enc_data['tag'])

    cipher = AES.new(key, AES.MODE_GCM, nonce=nonce)

    plaintext = cipher.decrypt_and_verify(ciphertext, tag)
    return plaintext.decode()


if __name__ == "__main__":
    key = get_random_bytes(32) 
    
    print("==== AES Encryption and Decryption Demo ====")
    message = input("Enter the message to encrypt: ")

    enc_data = encrypt_message(key, message)
    print("\nEncrypted Data:")
    print(enc_data)

    dec_message = decrypt_message(key, enc_data)
    print("\nDecrypted Message:")
    print(dec_message)
