#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, l[N], r[N];
bool present[N];
void init()
{
    for (int i = 0; i <= n; ++i)
    {
        r[i] = i + 1;
        l[i + 1] = i;
        if (i)
            present[i] = true;
    }
}
void removeItem(int x)
{
    r[l[x]] = r[x];
    l[r[x]] = l[x];
    present[x] = false;
}
void insertItem(int x, int u, int v)
{
    r[u] = l[v] = x;
    l[x] = u;
    r[x] = v;
    present[x] = true;
}
int frontItem()
{
    return r[0] == n + 1 ? 0 : r[0];
}
int main()
{
    cin >> n >> q;
    init();
    while (q--)
    {
        char op;
        cin >> op;
        if (op == 'D')
        {
            int x = frontItem();
            if (x)
                removeItem(x);
        }
        else
        {
            int x;
            cin >> x;
            if (present[x])
            {
                removeItem(x);
                if (op == 'F')
                    insertItem(x, 0, r[0]);
                else
                    insertItem(x, l[n + 1], n + 1);
            }
        }
        cout << frontItem() << "\n";
    }
}
