#include <bits/stdc++.h>
using namespace std;
void print(long long p, long long q)
{
    long long d = gcd(p, q);
    cout << p / d << " " << q / d << "\n";
}
int main()
{
    int n, k;
    cin >> n >> k;
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        s += a;
    }
    print(s * k, n);
}
