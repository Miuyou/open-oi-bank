#include <bits/stdc++.h>
using namespace std;
string s;
long long count_dir(int n, char c)
{
    if (n == 0)
        return 0;
    return (1LL << (n - 1)) - 1 + (s[n - 1] == c);
}
long long find_pos(int n, char c, long long k)
{
    long long left = count_dir(n - 1, c);
    if (k <= left)
        return find_pos(n - 1, c, k);
    k -= left;
    if (s[n - 1] == c && --k == 0)
        return 1LL << (n - 1);
    c = c == 'U' ? 'D' : 'U';
    long long pos = find_pos(n - 1, c, count_dir(n - 1, c) + 1 - k);
    return (1LL << n) - pos;
}
int main()
{
    int q;
    cin >> s >> q;
    int n = s.size();
    while (q--)
    {
        char c;
        long long k;
        cin >> c >> k;
        if (k > count_dir(n, c))
            cout << -1 << "\n";
        else
            cout << find_pos(n, c, k) << "\n";
    }
}
