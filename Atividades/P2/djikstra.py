def criar_mAdj(nos):

    lstTemp = []
    mAdj = []
    for i in  range(nos):
        for j in range(nos):
            if(i == j):
                num = 0
            else:
                num = int(input(f"mAdj({i + 1},{j + 1}): "))
                
                if(num < 0):
                    num = float("inf")
            lstTemp.append(num)
        mAdj.append(lstTemp.copy())
        lstTemp.clear()

    return mAdj

def criar_m(mAdj, origem):
    lstTemp = []
    m = []
    for i in range(0, 2):
        for j in range(len(mAdj)):
            if(i == 0):
                if(j == origem - 1):
                    lstTemp.append(0)
                else:
                    lstTemp.append(float("inf"))
            else:
                lstTemp.append(-1)
        m.append(lstTemp.copy())
        lstTemp.clear()

    return m

def dijkstra(mAdj, m, origem):
    
    origem = origem - 1
    min_index = -1
    atual = 0
    anterior = 0

    for i in range(len(mAdj)):
        if(mAdj[origem][i] < m[0][i] and mAdj[origem][i] != 0):
            m[0][i] = mAdj[origem][i]
            m[1][i] = origem
            atual = m[0][i]
            if(i != 0):
                if(anterior > atual):
                    min_index = i
            else:
                min_index = i
            anterior = atual
    
    if(min_index > -1):
        dijkstra(mAdj, m, min_index + 1)

    return m

mAdj = criar_mAdj(4)
print(mAdj)
m = criar_m(mAdj, 3)
print(m)
dj = dijkstra(mAdj, m, 3)
print(dj)