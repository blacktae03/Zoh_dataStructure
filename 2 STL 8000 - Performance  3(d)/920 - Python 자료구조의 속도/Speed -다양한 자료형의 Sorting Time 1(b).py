#
# Python으로 다양한 방법으로 built-in 정렬 작업의 시간 비교

import random
import string
import time
import numpy as np
import array as arr

# 길이 k인 랜덤 문자열 생성 (대소문자, 숫자 포함)"""
def Get_string_list(k, N):
    U=[]
    for w in range(N) :
        characters = string.ascii_letters + string.digits
        word = ''.join(random.choices(characters, k=k))
        U.append( word )
    return U

def Get_string_dict(k, N):
    D={}
    for w in range(N) :
        characters = string.ascii_letters + string.digits
        word = ''.join(random.choices(characters, k=k))
        D[w] = word
    return D

def Get_string_array(k, N):
    Uarray = arr.array('d', [])
    Uarray=[]
    for w in range(N) :
        characters = string.ascii_letters + string.digits
        word = ''.join(random.choices(characters, k=k))
        Uarray.append( word )
    return Uarray

def Get_string_set(k, N):
    myS= set()
    for w in range(N) :
        characters = string.ascii_letters + string.digits
        word = ''.join(random.choices(characters, k=k))
        myS.add( word )
    return myS

N = 1000000

Rwords = Get_string_list(10, N)
Dwords = Get_string_dict(10, N)
Awords = Get_string_array(10, N )
Bwords = Awords
Swords = Get_string_set(10,N)

tbegin= time.process_time()
Nwords = sorted ( Rwords)
tend = time.process_time()
print( f' 크기 { N:7}인 sorted( List ) 시간: {tend-tbegin:.3f} sec.')


tbegin= time.process_time()
Awords.sort( )
tend = time.process_time()
print( f' 크기 { N:7}인 array_.sort( List ) 시간: {tend-tbegin:.3f} sec.')

tbegin= time.process_time()
Rwords.sort( )
tend = time.process_time()
print( f' 크기 { N:7}인 List.sort( ): {tend-tbegin:.3f} sec.')


tbegin= time.process_time()
sorted_dict = dict(sorted( Dwords.items(), key=lambda item: item[1]))
tend = time.process_time()
print( f' 크기 { N:7}인 Dict의 value Sorting 시간: {tend-tbegin:.3f} sec.')

tbegin= time.process_time()
sorted_dict = dict(sorted( Dwords.items()))
tend = time.process_time()
print( f' 크기 { N:7}인 Dict의 key Sorting 시간: {tend-tbegin:.3f} sec.')


tbegin= time.process_time()
sorted_tuple = tuple( sorted( Swords ))
tend = time.process_time()
print( f' 크기 { N:7}인 Set을 정렬하고 tuple로 변환시간: {tend-tbegin:.3f} sec.')



tbegin= time.process_time()
sorted_np = np.sort( Bwords )
tend = time.process_time()
print( f' 크기 { N:7}인 array type을 numpy로 정렬: {tend-tbegin:.3f} sec.')


