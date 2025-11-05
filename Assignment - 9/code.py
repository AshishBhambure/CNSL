import hashlib

def compute_sha1(text):
    """Compute SHA-1 hash of a given text and return hexadecimal digest."""
    sha1 = hashlib.sha1()           
    sha1.update(text.encode())      
    return sha1.hexdigest()         

original_text = input("Enter original text: ")

original_hash = compute_sha1(original_text)
print(f"\nSHA-1 digest of original text: {original_hash}")

modified_text = input("\nEnter modified text (even a tiny change): ")
modified_hash = compute_sha1(modified_text)
print(f"SHA-1 digest of modified text: {modified_hash}")

if original_hash != modified_hash:
    print("\nHashes are different! This demonstrates the avalanche effect of SHA-1.")
else:
    print("\nHashes are the same (unlikely unless input is identical).")
