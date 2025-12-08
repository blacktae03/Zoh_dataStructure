
import hashlib


def hash7(w):
    w = str(w)  # 반드시 문자로 바꾸어야만 한다.
    hint = int( hashlib.md5( w.encode('utf-8')).hexdigest(), 16)  # 정수로
    hint = hint // 1000
    return( hint % 1000000 )


L = [ 783445, 4556, 16677, 72, 90, 7178]

for w in L :
    print("hash(", w, ")= ", hash7(w))