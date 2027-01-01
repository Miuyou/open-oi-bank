#include <bits/stdc++.h>
using namespace std;
int a[200005];
bool dirty[200005];
int main()
{
    int m, n, load = 0, save = 0;
    cin >> m >> n;
    for (int i = 0; i < m; ++i)
        a[i] = -1;
    for (int i = 1; i <= n; ++i)
    {
        char op;
        int x;
        cin >> op >> x;
        int j = x % m;
        if (a[j] != x)
        {
            ++load;
            if (dirty[j])
                ++save;
            a[j] = x;
            dirty[j] = false;
        }
        if (op == 'W')
            dirty[j] = true;
    }
    for (int i = 0; i < m; ++i)
        if (dirty[i])
            ++save;
    cout << load << ' ' << save;
}
