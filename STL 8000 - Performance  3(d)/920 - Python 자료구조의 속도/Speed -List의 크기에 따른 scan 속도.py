
"""
길이 N인 리스트 update 시간
"""

import time

S= 10
N = 25
for i in range(S,N) :

    C= 2**i
    ml= [0]*C            # 길이 N인 리스트 잽싸게 만들기
    point1 = time.process_time()
    for w in range( len( ml) ) :
        if w%2 == 0 : ml[w] == 0
        else : ml[w]=1
    point2 = time.process_time()
    print( f'> Size[ 2^{i:2d}] Update time= {point2-point1}')
