#include <bits/stdc++.h>
using namespace std;
char a[1000010];
int main()
{
    int n, q, ans = 0;
    cin >> n >> q >> (a + 1);
    while (q--)
    {
        int op, p;
        cin >> op >> p;
        if (op == 1)
        {
            while (p <= n && a[p] == '1')
            {
                a[p++] = '0';
                ans++;
            }
            if (p <= n)
            {
                a[p] = '1';
                ans++;
            }
        }
        else if (a[p] == '1')
        {
            a[p] = '0';
            ans++;
        }
    }
    cout << ans << "\n"
         << a + 1;
}
