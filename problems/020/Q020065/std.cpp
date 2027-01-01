#include <bits/stdc++.h>
using namespace std;
int main()
{
    int m, n;
    cin >> m >> n;
    vector<int> a(m + 1), sz(m + 2);
    for (int i = 1; i <= m; ++i)
    {
        a[i] = i;
        sz[i] = 1;
    }
    while (n--)
    {
        int i, lost = 0;
        char op;
        cin >> i >> op;
        int x = a[i], y = a[i + 1];
        if (op == 'X')
        {
            swap(a[i], a[i + 1]);
            ++sz[x];
            ++sz[y];
        }
        else
        {
            if (x != y)
            {
                for (int j = 1; j <= m; ++j)
                {
                    if (a[j] == y)
                        a[j] = x;
                }
                sz[x] += sz[y];
                sz[y] = 0;
            }
            if (op == 'H')
                sz[x] += 2;
            else
            {
                int z = 1;
                while (sz[z])
                    ++z;
                a[i] = a[i + 1] = z;
                sz[z] = 2;
                bool alive = false;
                for (int j = 1; j <= m; ++j)
                {
                    if (a[j] == x)
                        alive = true;
                }
                if (!alive)
                {
                    lost = sz[x];
                    sz[x] = 0;
                }
            }
        }
        cout << lost << "\n";
    }
}
