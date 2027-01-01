#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int f[N], cnt[N];
string s;
int main()
{
    int k;
    cin >> s >> k;
    int n = s.size();
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && s[i] != s[j])
            j = f[j];
        if (s[j] == s[i])
            j++;
        f[i + 1] = j;
    }
    for (int i = n; i; --i)
    {
        cnt[i]++;
        cnt[f[i]] += cnt[i];
    }
    int t = f[n];
    while (t && cnt[t] < k)
        t = f[t];
    if (t)
        cout << t << " " << cnt[t];
    else
        cout << "0 0";
}
