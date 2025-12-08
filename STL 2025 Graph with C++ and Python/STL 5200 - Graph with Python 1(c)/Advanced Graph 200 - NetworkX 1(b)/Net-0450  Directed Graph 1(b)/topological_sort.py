import networkx as nx
import numpy as np
import matplotlib.pyplot as plt
import pylab

DG = nx.DiGraph([(1, 2), (2, 3), (2, 4)])
print(list(nx.all_topological_sorts(DG)))

nx.draw_networkx_edge_labels(DG)