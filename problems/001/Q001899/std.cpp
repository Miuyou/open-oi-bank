#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long w, h;
        scanf("%lld%lld", &w, &h);
        printf("%lld\n", w + h - gcd(w, h));
    }
}
