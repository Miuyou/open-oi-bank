#include <bits/stdc++.h>
using namespace std;
long long a[3][4];
int main()
{
    for (auto &r : a)
        for (auto &x : r)
            cin >> x;
    int k = 0;
    for (int j = 0; j < 3; ++j)
    {
        int p = k;
        while (p < 3 && !a[p][j])
            ++p;
        if (p == 3)
            continue;
        for (int t = 0; t <= 3; ++t)
            swap(a[k][t], a[p][t]);
        for (int i = k + 1; i < 3; ++i)
        {
            long long v = a[i][j];
            for (int t = j; t <= 3; ++t)
                a[i][t] = a[i][t] * a[k][j] - a[k][t] * v;
        }
        ++k;
    }
    for (int i = k; i < 3; ++i)
        if (a[i][3])
        {
            cout << "NONE\n";
            return 0;
        }
    cout << (k == 1 ? "PLANE" : k == 2 ? "LINE"
                                       : "POINT")
         << "\n";
}
