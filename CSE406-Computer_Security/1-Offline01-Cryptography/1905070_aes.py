from BitVector import *
import random
import time

random.seed(10)

verbose = False

Sbox = (
    0x63, 0x7C, 0x77, 0x7B, 0xF2, 0x6B, 0x6F, 0xC5, 0x30, 0x01, 0x67, 0x2B, 0xFE, 0xD7, 0xAB, 0x76,
    0xCA, 0x82, 0xC9, 0x7D, 0xFA, 0x59, 0x47, 0xF0, 0xAD, 0xD4, 0xA2, 0xAF, 0x9C, 0xA4, 0x72, 0xC0,
    0xB7, 0xFD, 0x93, 0x26, 0x36, 0x3F, 0xF7, 0xCC, 0x34, 0xA5, 0xE5, 0xF1, 0x71, 0xD8, 0x31, 0x15,
    0x04, 0xC7, 0x23, 0xC3, 0x18, 0x96, 0x05, 0x9A, 0x07, 0x12, 0x80, 0xE2, 0xEB, 0x27, 0xB2, 0x75,
    0x09, 0x83, 0x2C, 0x1A, 0x1B, 0x6E, 0x5A, 0xA0, 0x52, 0x3B, 0xD6, 0xB3, 0x29, 0xE3, 0x2F, 0x84,
    0x53, 0xD1, 0x00, 0xED, 0x20, 0xFC, 0xB1, 0x5B, 0x6A, 0xCB, 0xBE, 0x39, 0x4A, 0x4C, 0x58, 0xCF,
    0xD0, 0xEF, 0xAA, 0xFB, 0x43, 0x4D, 0x33, 0x85, 0x45, 0xF9, 0x02, 0x7F, 0x50, 0x3C, 0x9F, 0xA8,
    0x51, 0xA3, 0x40, 0x8F, 0x92, 0x9D, 0x38, 0xF5, 0xBC, 0xB6, 0xDA, 0x21, 0x10, 0xFF, 0xF3, 0xD2,
    0xCD, 0x0C, 0x13, 0xEC, 0x5F, 0x97, 0x44, 0x17, 0xC4, 0xA7, 0x7E, 0x3D, 0x64, 0x5D, 0x19, 0x73,
    0x60, 0x81, 0x4F, 0xDC, 0x22, 0x2A, 0x90, 0x88, 0x46, 0xEE, 0xB8, 0x14, 0xDE, 0x5E, 0x0B, 0xDB,
    0xE0, 0x32, 0x3A, 0x0A, 0x49, 0x06, 0x24, 0x5C, 0xC2, 0xD3, 0xAC, 0x62, 0x91, 0x95, 0xE4, 0x79,
    0xE7, 0xC8, 0x37, 0x6D, 0x8D, 0xD5, 0x4E, 0xA9, 0x6C, 0x56, 0xF4, 0xEA, 0x65, 0x7A, 0xAE, 0x08,
    0xBA, 0x78, 0x25, 0x2E, 0x1C, 0xA6, 0xB4, 0xC6, 0xE8, 0xDD, 0x74, 0x1F, 0x4B, 0xBD, 0x8B, 0x8A,
    0x70, 0x3E, 0xB5, 0x66, 0x48, 0x03, 0xF6, 0x0E, 0x61, 0x35, 0x57, 0xB9, 0x86, 0xC1, 0x1D, 0x9E,
    0xE1, 0xF8, 0x98, 0x11, 0x69, 0xD9, 0x8E, 0x94, 0x9B, 0x1E, 0x87, 0xE9, 0xCE, 0x55, 0x28, 0xDF,
    0x8C, 0xA1, 0x89, 0x0D, 0xBF, 0xE6, 0x42, 0x68, 0x41, 0x99, 0x2D, 0x0F, 0xB0, 0x54, 0xBB, 0x16,
)

InvSbox = (
    0x52, 0x09, 0x6A, 0xD5, 0x30, 0x36, 0xA5, 0x38, 0xBF, 0x40, 0xA3, 0x9E, 0x81, 0xF3, 0xD7, 0xFB,
    0x7C, 0xE3, 0x39, 0x82, 0x9B, 0x2F, 0xFF, 0x87, 0x34, 0x8E, 0x43, 0x44, 0xC4, 0xDE, 0xE9, 0xCB,
    0x54, 0x7B, 0x94, 0x32, 0xA6, 0xC2, 0x23, 0x3D, 0xEE, 0x4C, 0x95, 0x0B, 0x42, 0xFA, 0xC3, 0x4E,
    0x08, 0x2E, 0xA1, 0x66, 0x28, 0xD9, 0x24, 0xB2, 0x76, 0x5B, 0xA2, 0x49, 0x6D, 0x8B, 0xD1, 0x25,
    0x72, 0xF8, 0xF6, 0x64, 0x86, 0x68, 0x98, 0x16, 0xD4, 0xA4, 0x5C, 0xCC, 0x5D, 0x65, 0xB6, 0x92,
    0x6C, 0x70, 0x48, 0x50, 0xFD, 0xED, 0xB9, 0xDA, 0x5E, 0x15, 0x46, 0x57, 0xA7, 0x8D, 0x9D, 0x84,
    0x90, 0xD8, 0xAB, 0x00, 0x8C, 0xBC, 0xD3, 0x0A, 0xF7, 0xE4, 0x58, 0x05, 0xB8, 0xB3, 0x45, 0x06,
    0xD0, 0x2C, 0x1E, 0x8F, 0xCA, 0x3F, 0x0F, 0x02, 0xC1, 0xAF, 0xBD, 0x03, 0x01, 0x13, 0x8A, 0x6B,
    0x3A, 0x91, 0x11, 0x41, 0x4F, 0x67, 0xDC, 0xEA, 0x97, 0xF2, 0xCF, 0xCE, 0xF0, 0xB4, 0xE6, 0x73,
    0x96, 0xAC, 0x74, 0x22, 0xE7, 0xAD, 0x35, 0x85, 0xE2, 0xF9, 0x37, 0xE8, 0x1C, 0x75, 0xDF, 0x6E,
    0x47, 0xF1, 0x1A, 0x71, 0x1D, 0x29, 0xC5, 0x89, 0x6F, 0xB7, 0x62, 0x0E, 0xAA, 0x18, 0xBE, 0x1B,
    0xFC, 0x56, 0x3E, 0x4B, 0xC6, 0xD2, 0x79, 0x20, 0x9A, 0xDB, 0xC0, 0xFE, 0x78, 0xCD, 0x5A, 0xF4,
    0x1F, 0xDD, 0xA8, 0x33, 0x88, 0x07, 0xC7, 0x31, 0xB1, 0x12, 0x10, 0x59, 0x27, 0x80, 0xEC, 0x5F,
    0x60, 0x51, 0x7F, 0xA9, 0x19, 0xB5, 0x4A, 0x0D, 0x2D, 0xE5, 0x7A, 0x9F, 0x93, 0xC9, 0x9C, 0xEF,
    0xA0, 0xE0, 0x3B, 0x4D, 0xAE, 0x2A, 0xF5, 0xB0, 0xC8, 0xEB, 0xBB, 0x3C, 0x83, 0x53, 0x99, 0x61,
    0x17, 0x2B, 0x04, 0x7E, 0xBA, 0x77, 0xD6, 0x26, 0xE1, 0x69, 0x14, 0x63, 0x55, 0x21, 0x0C, 0x7D,
)

Mixer = [
    [BitVector(hexstring="02"), BitVector(hexstring="03"), BitVector(hexstring="01"), BitVector(hexstring="01")],
    [BitVector(hexstring="01"), BitVector(hexstring="02"), BitVector(hexstring="03"), BitVector(hexstring="01")],
    [BitVector(hexstring="01"), BitVector(hexstring="01"), BitVector(hexstring="02"), BitVector(hexstring="03")],
    [BitVector(hexstring="03"), BitVector(hexstring="01"), BitVector(hexstring="01"), BitVector(hexstring="02")]
]

InvMixer = [
    [BitVector(hexstring="0E"), BitVector(hexstring="0B"), BitVector(hexstring="0D"), BitVector(hexstring="09")],
    [BitVector(hexstring="09"), BitVector(hexstring="0E"), BitVector(hexstring="0B"), BitVector(hexstring="0D")],
    [BitVector(hexstring="0D"), BitVector(hexstring="09"), BitVector(hexstring="0E"), BitVector(hexstring="0B")],
    [BitVector(hexstring="0B"), BitVector(hexstring="0D"), BitVector(hexstring="09"), BitVector(hexstring="0E")]
]

AES_modulus = BitVector(bitstring='100011011')

key_length = 128
rounds = 10
null_pad = 0x00
space_pad = 0x20
round_constants=[0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36]
round_keys = []

init_vector = BitVector(intVal=0, size=128)

def hex_string(bv):
    return ' '.join(bv.get_bitvector_in_hex()[i:i+2] for i in range(0, int(len(bv)/4), 2)).upper()

def s_box(bv):
    for i in range(0, len(bv), 8):
        bv[i:i+8] = BitVector(intVal=Sbox[int(bv[i:i+8])], size=8)
    return bv

def inv_s_box(bv):
    for i in range(0, len(bv), 8):
        bv[i:i+8] = BitVector(intVal=InvSbox[int(bv[i:i+8])], size=8)
    return bv

def pad_message(message_bv, pad_chr):
    while len(message_bv) % 128 != 0:
        message_bv += BitVector(intVal=pad_chr, size = 8)
    return message_bv

def key_schedule(key_bv):
    round_keys.clear()
    
    # RoundKey 0 : w[0:3]
    round_keys.append([key_bv[i:i+4*8].deep_copy() for i in range(0, len(key_bv), 4*8)])

    for i in range (rounds):
        round_key = []
        # g(w[i*4 + 3])
        round_key.append(round_keys[i][3].deep_copy()) # copying w[i*4 + 3]
        round_key[0] << 8  # circular byte left shift
        round_key[0] = s_box(round_key[0])# byte substitution
        round_key[0] = round_key[0] ^ BitVector(intVal=(round_constants[i] << 8*3), size=8*4)# add round constant
        
        # w[i*4] = w[(i-1)*4] ^ g(w[i*4 + 3])
        round_key[0] = round_key[0] ^ round_keys[i][0]
        for j in range(3):
            round_key.append(round_key[j].deep_copy()^round_keys[i][j+1])
        round_keys.append(round_key)
    
    if verbose:    
        # verify round keys
        print('round keys:')
        for i in range(len(round_keys)):
            print(i, end=": ")
            for j in range(len(round_keys[i])):
                print(hex_string(round_keys[i][j]), end=" ")
            print() 
        print()

def get_init_vector(debug):
    return  BitVector(intVal=0, size=128) if debug else BitVector(intVal=random.getrandbits(128), size=128)

def add_round_key(cipher_block, n):
    if n not in range(rounds + 1):
        return cipher_block
    for i in range(len(cipher_block)):
        for j in range(len(cipher_block[i])):
            cipher_block[i][j] ^= round_keys[n][j][i*8:i*8+8]
    return cipher_block

def sub_bytes(cipher_block):
    for i in range(len(cipher_block)):
        for j in range(len(cipher_block[i])):
            cipher_block[i][j] = s_box(cipher_block[i][j])
    return cipher_block

def inv_sub_bytes(cipher_block):
    for i in range(len(cipher_block)):
        for j in range(len(cipher_block[i])):
            cipher_block[i][j] = inv_s_box(cipher_block[i][j])
    return cipher_block

def shift_row(cipher_block):
    for i in range(len(cipher_block)):
        cipher_block[i] = cipher_block[i][i:] + cipher_block[i][:i]
    return cipher_block

def inv_shift_row(cipher_block):
    for i in range(len(cipher_block)):
        cipher_block[i] = cipher_block[i][len(cipher_block[i])-i:] + cipher_block[i][:len(cipher_block[i])-i]
    return cipher_block

def mix_cols(cipher_block):
    result = [[BitVector(intVal=0, size=8) for i in range(len(cipher_block))] for j in range(len(cipher_block))]
    for i in range(len(cipher_block)):
        for j in range(len(cipher_block[i])):
            for k in range(len(cipher_block)):
                result[i][j] ^= Mixer[i][k].gf_multiply_modular(cipher_block[k][j], AES_modulus, 8)
    return result

def inv_mix_cols(cipher_block):
    result = [[BitVector(intVal=0, size=8) for i in range(len(cipher_block))] for j in range(len(cipher_block))]
    for i in range(len(cipher_block)):
        for j in range(len(cipher_block[i])):
            for k in range(len(cipher_block)):
                result[i][j] ^= InvMixer[i][k].gf_multiply_modular(cipher_block[k][j], AES_modulus, 8)
    return result

def aes_encrypt(cipher_block):
    cipher_block = add_round_key(cipher_block, 0) # add round key 0
    for i in range(1, rounds): # 9 rounds
        cipher_block = sub_bytes(cipher_block) # s-bytes
        cipher_block = shift_row(cipher_block)# shift row
        cipher_block = mix_cols(cipher_block) # mix col
        cipher_block = add_round_key(cipher_block, i) # add round key
    
    # 10th round
    cipher_block = sub_bytes(cipher_block) # s-bytes
    cipher_block = shift_row(cipher_block)# shift row
    cipher_block = add_round_key(cipher_block, 10) # add round key

    if verbose:    
        # verify aes encryption
        print('aes encrypt:')
        for j in range(len(cipher_block)):
            print(j, end=": ")
            for k in range(len(cipher_block[j])):
                print(hex_string(cipher_block[j][k]), end=" ")
            print() 
        print()

    return cipher_block

def aes_decrypt(cipher_block):
    cipher_block = add_round_key(cipher_block, 10)
    for i in range(1, rounds):
        cipher_block = inv_shift_row(cipher_block)
        cipher_block = inv_sub_bytes(cipher_block)
        cipher_block = add_round_key(cipher_block, rounds-i)
        cipher_block = inv_mix_cols(cipher_block)
    cipher_block = inv_shift_row(cipher_block)
    cipher_block = inv_sub_bytes(cipher_block)
    cipher_block = add_round_key(cipher_block, 0)
    return cipher_block

def encrypt(message_bv):
    init_vector = get_init_vector(debug = False)
    message_bv = pad_message(message_bv, null_pad)
    cipher_block_0 = [[init_vector[i+j:i+j+8].deep_copy() for j in range(0, 4*8, 8)] for i in range(0, 4*4*8, 4*8)]
    cipher_bv = init_vector.deep_copy()
    
    if verbose:    
        # verify init vector
        print('init vector:')
        print(hex_string(init_vector))
        for i in range(len(cipher_block_0)):
            print(i, end=": ")
            for j in range(len(cipher_block_0[i])):
                print(hex_string(cipher_block_0[i][j]), end=" ")
            print() 
        print()
    
    for i in range(0, int(len(message_bv)), 128):
        cipher_block_1 = [[message_bv[i+j+k:i+j+k+8].deep_copy() for k in range(0, 4*4*8, 4*8)] for j in range(0, 4*8, 8)]
        if verbose:    
            # verify message blocks
            print('message block '+ str(i) + ':')
            print(hex_string(message_bv))
            for j in range(len(cipher_block_1)):
                print(j, end=": ")
                for k in range(len(cipher_block_1[j])):
                    print(hex_string(cipher_block_1[j][k]), end=" ")
                print() 
            print()
        cipher_block_1 = [[cipher_block_0[j][k]^cipher_block_1[j][k] for k in range(len(cipher_block_1[j]))] for j in range(len(cipher_block_1))]
        if verbose:    
            # verify p_i ^ c_(i-1)
            print('p_i ^ c_(i-1) '+ str(i) + ':')
            for j in range(len(cipher_block_1)):
                print(j, end=": ")
                for k in range(len(cipher_block_1[j])):
                    print(hex_string(cipher_block_1[j][k]), end=" ")
                print() 
            print()
        cipher_block_0 = aes_encrypt(cipher_block_1)
        for j in range(len(cipher_block_0)):
            for k in range(len(cipher_block_0[j])):
                cipher_bv += cipher_block_0[j][k]

    if verbose:
        print('cipher text:')
        print(hex_string(cipher_bv))
        print()

    return cipher_bv

def decrypt(cipher_bv):
    plain_bv = BitVector(size = 0)
    init_vector_recovered = cipher_bv[0:128].deep_copy()
    cipher_block_0 = [[init_vector_recovered[i+j:i+j+8].deep_copy() for j in range(0, 4*8, 8)] for i in range(0, 4*4*8, 4*8)]
    if verbose:    
        # verify init vector
        print('init vector recovered:')
        print(hex_string(init_vector_recovered))
        for i in range(len(cipher_block_0)):
            print(i, end=": ")
            for j in range(len(cipher_block_0[i])):
                print(hex_string(cipher_block_0[i][j]), end=" ")
            print() 
        print()

    for i in range(128, len(cipher_bv), 128):
        cipher_block_1 = [[cipher_bv[i+j+k:i+j+k+8].deep_copy() for k in range(0, 4*8, 8)] for j in range(0, 4*4*8, 4*8)]
        if verbose:
            # verify cipher block
            print('cipher block recovered '+ str(int(i/128) -1) +':')
            for x in range(len(cipher_block_1)):
                print(x, end=": ")
                for y in range(len(cipher_block_1[x])):
                    print(hex_string(cipher_block_1[x][y]), end=" ")
                print() 
            print()

        plain_block = aes_decrypt(cipher_block_1)
        for j in range(len(plain_block)):
            for k in range(len(plain_block[j])):
                plain_block[j][k] ^= cipher_block_0[j][k]
        for j in range(len(plain_block)):
            for k in range(len(plain_block[j])):
                plain_bv += plain_block[k][j]
        cipher_block_0 = cipher_block_1
    return plain_bv


def fix_key(key_bv, pad_chr):
    if len(key_bv) < key_length:
        print('Key size is too small, adding padding to the key...\n')
    
    while len(key_bv) < key_length:
        key_bv += BitVector(intVal=pad_chr, size = 8)
    if len(key_bv) > key_length:
        print('Key size is too big, truncating the key ...\n')
        key_bv = key_bv[:key_length]
    return key_bv


def show_input(name, input_bv):
    print(name + ':')
    print('In ASCII: ' + input_bv.get_bitvector_in_ascii())
    print('In HEX: ' + hex_string(input_bv))
    print()

def show_output(name, output_bv):
    print(name + ':')
    print('In HEX: ' + hex_string(output_bv))
    print('In ASCII: ' + output_bv.get_bitvector_in_ascii())
    print()


if __name__ == '__main__':
    debug = False
    if debug:
        key = 'Thats my Kung Fu'
        message = 'Two One Nine Two'
    else:
        key = print('Enter key: ')
        message = print('Enter plain text: ')

    key_bv = BitVector(textstring=key)
    message_bv = BitVector(textstring=message)

    key_bv = fix_key(key_bv, null_pad)

    show_input('Key', key_bv)
    show_input('Plain Text', message_bv)

    start = time.time()
    key_schedule(key_bv)
    end = time.time()
    ks_time = (end - start) * 1000

    start = time.time()
    cipher_bv = encrypt(message_bv)
    end = time.time()
    enc_time = (end - start) * 1000

    show_output('Ciphered Text', cipher_bv)

    start = time.time()
    plain_bv = decrypt(cipher_bv)
    end = time.time()
    dec_time = (end - start) * 1000

    show_output('Deciphered Text', plain_bv)

    print('Show Execution Time Details:')
    print('Key Schedule Time:  ' + f"{ks_time:.4f}" + ' ms')
    print('Encryption Time:  ' + f"{enc_time:.4f}" + ' ms')
    print('Decryption Time:  ' + f"{dec_time:.4f}" + ' ms')
