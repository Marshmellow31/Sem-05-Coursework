# Lab 11: Diffie-Hellman Key Exchange with Man-in-the-Middle Attack
# Course : CS369 Cryptography

import random


# Make a private key: a random number between 2 and p-2
def make_private_key(p):
    return random.randint(2, p - 2)


# Make a public key: g^private mod p
def make_public_key(g, private_key, p):
    return pow(g, private_key, p)


# Make the shared key: (other person's public key)^private mod p
def make_shared_key(other_public_key, private_key, p):
    return pow(other_public_key, private_key, p)


# Toy encryption: add the key to the message
def encrypt(message, key, p):
    return (message + key) % p


# Toy decryption: subtract the key from the cipher
def decrypt(cipher, key, p):
    return (cipher - key) % p


# ---------------- Public values ----------------
print("===== Diffie-Hellman with Man-in-the-Middle Attack =====")

p_text = input("Enter prime p (press Enter for 23): ")
if p_text == "":
    p = 23
else:
    p = int(p_text)

g_text = input("Enter generator g (press Enter for 5): ")
if g_text == "":
    g = 5
else:
    g = int(g_text)

print("Public values: p =", p, ", g =", g)


# ================= PART 1: Normal Diffie-Hellman =================
print("\n===== PART 1: Normal Diffie-Hellman =====")

a = make_private_key(p)        # Alice's secret
b = make_private_key(p)        # Bob's secret
A = make_public_key(g, a, p)   # Alice's public key
B = make_public_key(g, b, p)   # Bob's public key

print("Alice: private a =", a, ", public A =", A)
print("Bob  : private b =", b, ", public B =", B)

alice_key = make_shared_key(B, a, p)
bob_key = make_shared_key(A, b, p)

print("Alice's shared key =", alice_key)
print("Bob's shared key   =", bob_key)

if alice_key == bob_key:
    print("Keys match. Alice and Bob now share a secret key.")
else:
    print("Keys do not match!")


# ================= PART 2: Man-in-the-Middle Attack =================
print("\n===== PART 2: Man-in-the-Middle Attack =====")

a = make_private_key(p)
b = make_private_key(p)
A = make_public_key(g, a, p)
B = make_public_key(g, b, p)

# Mallory makes two key pairs: one to fool Alice, one to fool Bob
m1 = make_private_key(p)
m2 = make_private_key(p)
M1 = make_public_key(g, m1, p)
M2 = make_public_key(g, m2, p)

print("Alice  : private a  =", a, ", public A  =", A)
print("Bob    : private b  =", b, ", public B  =", B)
print("Mallory: private m1 =", m1, ", public M1 =", M1, "(given to Alice)")
print("Mallory: private m2 =", m2, ", public M2 =", M2, "(given to Bob)")

print("\nAlice sends A, but Mallory catches it and gives Bob M2 instead.")
print("Bob sends B, but Mallory catches it and gives Alice M1 instead.")

alice_key = make_shared_key(M1, a, p)            # Alice thinks she shares this with Bob
bob_key = make_shared_key(M2, b, p)              # Bob thinks he shares this with Alice
mallory_alice_key = make_shared_key(A, m1, p)    # Mallory's key with Alice
mallory_bob_key = make_shared_key(B, m2, p)      # Mallory's key with Bob

print("\nAlice's key           =", alice_key)
print("Mallory's key (Alice) =", mallory_alice_key)
print("Bob's key             =", bob_key)
print("Mallory's key (Bob)   =", mallory_bob_key)

if alice_key == mallory_alice_key and bob_key == mallory_bob_key:
    print("Mallory shares a key with BOTH Alice and Bob!")


# ---------------- Message interception ----------------
print("\n===== Message Interception =====")

message = 10                     # Alice's secret message (a number smaller than p)
print("Alice's message      =", message)

cipher = encrypt(message, alice_key, p)
print("Alice sends cipher   =", cipher)

stolen = decrypt(cipher, mallory_alice_key, p)
print("Mallory reads it     =", stolen)

fake_message = 20                # Mallory changes the message
fake_cipher = encrypt(fake_message, mallory_bob_key, p)
print("Mallory sends cipher =", fake_cipher, "(fake message", fake_message, ")")

received = decrypt(fake_cipher, bob_key, p)
print("Bob receives         =", received)

print("\nBob thinks the message came from Alice. The attack worked!")
print("Fix: verify public keys using digital signatures or certificates.")
