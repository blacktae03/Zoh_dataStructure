
import networkx as nx
import matplotlib.pyplot as plt
import math


G = nx.Graph()  # Creat empty graph
V= [1,2,5,6,7,9,10,12,13,14]
E = [(1,2), (2,5), (1,5), (6,7), (6,9), (6,10), (11,100) ]

G.add_nodes_from( V )   # A list of nodes
G.add_edges_from( E )


pos = nx.spring_layout(G, seed=2020)     # 위치를 지정한다.


nx.draw_networkx_nodes(G,pos,node_color='red', node_size=60) # 그리려는 그래프의 속성을 설정해 준다
nx.draw_networkx_edges(G,pos,width=2)
nx.draw_networkx_labels(G,pos,font_color='green', font_size=5,font_family='sans-serif')

w = nx.number_connected_components(G)
compos= nx.connected_components(G)
print(f' 연결성분의 수 = {w}')

for w in compos :
    print( "개별 연결성분=", w )

plt.axis('off')
plt.show( ) # 그려진 그림을 화면에 matplotlib으로 뿌림



