#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int pos[N];
long long ans[N];
int main()
{
    int n;
    cin >> n;
    bool active = false, wide = false;
    int last = 0, first = 0, cnt = 0, q = 0;
    long long x = 0;
    for (int i = 1; i <= n; ++i)
    {
        char op;
        cin >> op;
        if (op != 'R')
        {
            int b;
            cin >> x >> b;
            active = op == 'L';
            last = i;
            if (b)
                wide = active;
            continue;
        }
        if (wide != active)
        {
            if (!first)
                first = i;
            pos[++cnt] = last;
            wide = active;
        }
        ans[++q] = x;
    }
    cout << first << "\n";
    cout << cnt;
    for (int i = 1; i <= cnt; ++i)
        cout << " " << pos[i];
    cout << "\n";
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << (i == q ? '\n' : ' ');
}
