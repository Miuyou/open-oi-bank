#include <bits/stdc++.h>
using namespace std;
int cnt[10];
string get(int t)
{
    int a = cnt[2] - t, b = cnt[3] - t;
    int c[10] = {};
    c[8] = a / 3;
    if (a % 3 == 1)
        c[2] = 1;
    if (a % 3 == 2)
        c[4] = 1;
    c[9] = b / 2;
    c[3] = b % 2;
    c[6] = t;
    c[5] = cnt[5];
    c[7] = cnt[7];
    string s;
    for (int d = 2; d <= 9; ++d)
        s.append(c[d], '0' + d);
    return s;
}
int main()
{
    long long n;
    cin >> n;
    if (n <= 1)
    {
        cout << (n ? 1 : 10);
        return 0;
    }
    for (int p : {2, 3, 5, 7})
    {
        while (n % p == 0)
        {
            n /= p;
            ++cnt[p];
        }
    }
    if (n != 1)
    {
        puts("-1");
        return 0;
    }
    string ans = get(0);
    if (cnt[2] && cnt[3])
    {
        string s = get(1);
        if (s.size() < ans.size() || (s.size() == ans.size() && s < ans))
            ans = s;
    }
    cout << ans;
}
