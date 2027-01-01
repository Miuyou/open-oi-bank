#include <bits/stdc++.h>
using namespace std;
int a[3010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (q--)
    {
        int x;
        cin >> x;
        int i = 1;
        while (i < n && a[i] != x)
            ++i;
        for (int j = i; j > 1; --j)
            a[j] = a[j - 1];
        a[1] = x;
    }
    for (int i = 1; i <= n; ++i)
        cout << a[i] << (i == n ? '\n' : ' ');
}
