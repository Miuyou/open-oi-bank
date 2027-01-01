#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], rk[N];
char s[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        rk[a[i]] = i;
    }
    int c = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1 && rk[a[i - 1] + 1] > rk[a[i] + 1])
            ++c;
        if (c >= k)
        {
            cout << -1;
            return 0;
        }
        s[a[i]] = 'a' + c;
    }
    cout << s + 1;
}
