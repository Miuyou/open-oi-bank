#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, k, s = 0;
    cin >> n >> k;
    for (long long i = n; i; i /= k)
        s += i;
    cout << s << " " << s + n;
}
