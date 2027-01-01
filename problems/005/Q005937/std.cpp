#include <bits/stdc++.h>
using namespace std;
const int N = 2000010;
bool f[N];
void init(int n)
{
    f[0] = f[1] = 1;
    for (int i = 2; i * i <= n; ++i)
        if (!f[i])
            for (int j = i * i; j <= n; j += i)
                f[j] = 1;
}
long long a[200010];
int main()
{
    int n;
    cin >> n;
    long long m = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    init(sqrt(m) + 1);
    for (int i = 1; i <= n; ++i)
    {
        long long d = sqrt(a[i]);
        while (d * d < a[i])
            ++d;
        while (d * d > a[i])
            --d;
        printf("%d%c", d * d == a[i] && !f[d], i == n ? '\n' : ' ');
    }
}
