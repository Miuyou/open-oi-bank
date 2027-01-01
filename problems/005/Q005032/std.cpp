#include <bits/stdc++.h>
using namespace std;
long long p[200010];
queue<int> a;
int main()
{
    int b, m, q;
    cin >> b >> m >> q;
    p[0] = 1 % m;
    for (int i = 1; i <= q; ++i)
        p[i] = p[i - 1] * b % m;
    long long ans = 0;
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int x;
            cin >> x;
            a.push(x);
            ans = (ans * b + x) % m;
        }
        else if (op == 2)
        {
            int x = a.front();
            a.pop();
            ans = (ans - x * p[a.size()] % m + m) % m;
        }
        else
            cout << ans << "\n";
    }
}
