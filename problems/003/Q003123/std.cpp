#include <bits/stdc++.h>
using namespace std;
map<string, int> cnt;
int main()
{
    int n;
    long long ans = 0;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        int id[26] = {}, k = 0;
        for (char &c : s)
        {
            int x = c - 'a';
            if (!id[x])
                id[x] = ++k;
            c = 'a' + id[x] - 1;
        }
        ans += cnt[s]++;
    }
    cout << cnt.size() << " " << ans;
}
