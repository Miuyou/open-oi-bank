#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, k, s, v;
    cin >> n >> k >> s >> v;
    puts(n % k || s == n / k * v ? "Yes" : "No");
}
