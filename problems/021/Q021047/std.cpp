#include <bits/stdc++.h>
using namespace std;
const int N = 6010;
int b[N], p[N], a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        for (int j = i; j > i - c; --j)
            p[j] = p[j - 1];
        p[i - c] = i;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1 && b[i - 1] == b[i] && p[i - 1] > p[i])
        {
            cout << -1;
            return 0;
        }
        a[p[i]] = b[i];
    }
    for (int i = 1; i <= n; ++i)
        cout << a[i] << (i == n ? "\n" : " ");
}
