class Solution {
  public:
    int getMinDiff(vector<int> &arr, int k) {
        int n=arr.size();
              sort(arr.begin(),arr.end());
              int mindiff=arr[n-1]-arr[0];
              for(int i=0;i<n-1;i++){
                  int minval=min(arr[0]+k,arr[i+1]-k);
                  if(minval<0) continue;
                  int maxval=max(arr[i]+k,arr[n-1]-k);
                  mindiff=min(mindiff,maxval-minval);

              }
              return mindiff;
        
    }
};