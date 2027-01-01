#include <bits/stdc++.h>
using namespace std;
int a[5010], id[5010];
int main()
{
    int n, t, sum = 0;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        id[i] = i;
    }
    for (int i = 1; i <= t; ++i)
    {
        int p = i;
        for (int j = i + 1; j <= n; ++j)
            if (a[id[j]] < a[id[p]])
                p = j;
        int x = id[p];
        sum += p - i;
        for (int j = p; j > i; --j)
            id[j] = id[j - 1];
        id[i] = x;
    }
    cout << sum << "\n";
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << id[i];
    }
}
