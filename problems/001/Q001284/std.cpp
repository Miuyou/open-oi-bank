#include <bits/stdc++.h>
using namespace std;
long long a[3];
long long pair_count(long long x)
{
    return x * (x - 1) / 2;
}
int main()
{
    char c;
    long long n = 0, one = 0, two = 0;
    while (cin >> c)
    {
        if (c == 'R')
            ++a[0];
        if (c == 'S')
            ++a[1];
        if (c == 'P')
            ++a[2];
        ++n;
    }
    for (int i = 0; i < 3; ++i)
    {
        int j = (i + 1) % 3;
        one += a[i] * pair_count(a[j]);
        two += pair_count(a[i]) * a[j];
    }
    cout << n * (n - 1) * (n - 2) / 6 - one - two << " " << one << " " << two << "\n";
}
