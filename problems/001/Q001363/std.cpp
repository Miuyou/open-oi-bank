#include <bits/stdc++.h>
using namespace std;
int a[200005], id[200005];

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        id[i] = i;
    }
    int cnt = 0;
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        if (a[id[l]] > a[id[r]])
        {
            swap(id[l], id[r]);
            ++cnt;
        }
    }
    cout << cnt << '\n';
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << ' ';
        cout << id[i];
    }
}
