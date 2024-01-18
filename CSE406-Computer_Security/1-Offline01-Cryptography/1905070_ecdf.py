import random
import time
import math

# generate shared parameters
a = -3
b = 0x64210519e59c80e70fa7e9ab72243049feb8deecc146b9b1
p = 1769

def point_add(Px, Py, Qx, Qy):
    s = ((Qy - Py)/(Qx  -Px)) % p
    Rx = (s**2 - Px - Qx) % p
    Ry = (s*(Px - Rx) - Py) % p
    return (Rx, Ry)

def point_double(Px, Py):
    s = ((3*Px**2 + a)/ 2*Py) % p
    Rx = (s**2 - 2*Px) % p
    Ry = (s*(Px - Rx) - Py) % p
    return (Rx, Ry)

def point_calc(Px, Py, k):
    if k == 1:
        return (Px, Py)
    if k == 2:
        return point_double(Px, Py)
    if k%2 == 0:
        (Rx, Ry) = point_calc(Px, Py, int(k/2))
        return point_double(Rx, Ry)
    else:
        (Rx, Ry) = point_calc(Px, Py, int(k-1))
        return point_add(Px, Py, Rx, Ry)

if __name__ == '__main__':
    for k in [128, 192, 256]:
        a_time = 0
        b_time = 0
        r_time = 0
        for i in range(5):
            Gx = random.getrandbits(k)
            Gy = math.sqrt((Gx**3 + a*Gx + b)%p)
            
            # generate public keys
            start = time.time()
            kA = random.getrandbits(k) % p
            (Ax, Ay) = point_calc(Gx, Gy, kA)
            end = time.time()
            a_time += (end-start)*1000/5

            start = time.time()
            kB = random.getrandbits(k) % p
            (Bx, By) = point_calc(Gx, Gy, kB)
            end = time.time()
            b_time += (end-start)*1000/5


            # generate private key
            start = time.time()
            (RAx, RAy) = point_calc(Bx, By, kA)
            (RBx, RBy) = point_calc(Ax, Ay, kB)
            end = time.time()
            r_time = (end-start)*1000/10
        
        print('k = ' + str(k) + ':')
        print('\tavg. T_a:  ' + f"{a_time:.4f}" + ' ms')
        print('\tavg. T_b:  ' + f"{b_time:.4f}" + ' ms')
        print('\tavg. T_r:  ' + f"{r_time:.4f}" + ' ms')
        print()