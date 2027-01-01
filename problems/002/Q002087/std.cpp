#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int b[N];
long long a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    for (int j = 1; j <= 3; ++j)
        for (int i = 1; i <= n; ++i)
        {
            int x;
            scanf("%d", &x);
            a[i] += x;
        }
    for (int i = n; i >= 1; --i)
    {
        a[i - 1] += a[i] / b[i];
        a[i] %= b[i];
    }
    cout << a[0] << "\n";
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", a[i], i == n ? '\n' : ' ');
}
