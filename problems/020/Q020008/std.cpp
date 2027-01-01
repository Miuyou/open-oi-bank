#include <bits/stdc++.h>
using namespace std;
const int N = 200010, K = 18;
class Column
{
    struct Node
    {
        long long h, w;
        int c, p[K];
    };
    static Node a[N];
    static int cnt;
    int top = 0;

public:
    void add(long long d, int c)
    {
        int u = ++cnt;
        a[u].h = a[top].h + d;
        a[u].w = a[top].w + d * c;
        a[u].c = c;
        a[u].p[0] = top;
        for (int j = 1; j < K; ++j)
        {
            int v = a[u].p[j - 1];
            a[u].p[j] = a[v].p[j - 1];
        }
        top = u;
    }
    long long cut(long long d)
    {
        if (a[top].h < d)
            return -1;
        long long h = a[top].h - d, w = a[top].w;
        int u = top;
        for (int j = K - 1; j >= 0; --j)
        {
            int v = a[u].p[j];
            if (a[v].h > h)
                u = v;
        }
        top = a[u].p[0];
        if (a[top].h < h)
            add(h - a[top].h, a[u].c);
        return w - a[top].w;
    }
    void print() const
    {
        cout << a[top].h << " " << a[top].w << "\n";
    }
};
Column::Node Column::a[N];
int Column::cnt;
Column t[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        char op;
        int x;
        cin >> op >> x;
        if (op == 'A')
        {
            int d, c;
            cin >> d >> c;
            t[x].add(d, c);
        }
        else if (op == 'C')
        {
            int y;
            cin >> y;
            t[y] = t[x];
        }
        else if (op == 'E')
        {
            long long d;
            cin >> d;
            cout << t[x].cut(d) << "\n";
        }
        else
            t[x].print();
    }
}
