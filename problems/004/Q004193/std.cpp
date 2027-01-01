#include <bits/stdc++.h>
using namespace std;
int a[210][210], inv[210];
int main()
{
    int n, e = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
        {
            cin >> a[i][j];
            if (!a[i][j])
            {
                cout << "CLOSED";
                return 0;
            }
        }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            for (int k = 1; k <= n; ++k)
                if (a[a[i][j]][k] != a[i][a[j][k]])
                {
                    cout << "ASSOCIATIVE";
                    return 0;
                }
    for (int i = 1; i <= n; ++i)
    {
        bool ok = true;
        for (int j = 1; j <= n; ++j)
            if (a[i][j] != j || a[j][i] != j)
                ok = false;
        if (ok)
            e = i;
    }
    if (!e)
    {
        cout << "IDENTITY";
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            if (a[i][j] == e && a[j][i] == e)
                inv[i] = j;
        if (!inv[i])
        {
            cout << "INVERSE";
            return 0;
        }
    }
    cout << "GROUP " << e << "\n";
    for (int i = 1; i <= n; ++i)
        cout << inv[i] << (i == n ? '\n' : ' ');
}
