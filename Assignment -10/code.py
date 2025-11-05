from Crypto.Signature import DSS
from Crypto.Hash import SHA256
from Crypto.PublicKey import DSA

# 1. Key Generation
key = DSA.generate(2048)  # private key
public_key = key.publickey()  # public key

# 2. Message Signing
message = b"Hello Digital Signature"
hash_msg = SHA256.new(message)
signer = DSS.new(key, 'fips-186-3')
signature = signer.sign(hash_msg)

# 3. Signature Verification
verifier = DSS.new(public_key, 'fips-186-3')
try:
    verifier.verify(hash_msg, signature)
    print("Signature is valid!")
except ValueError:
    print("Signature is invalid!")

# 4. Demonstrating Tampering
tampered_message = b"Hello Tampered"
hash_tampered = SHA256.new(tampered_message)


try:
    verifier.verify(hash_tampered, signature)
    print("Signature is valid!")
except ValueError:
    print("Tampered signature detected!")
