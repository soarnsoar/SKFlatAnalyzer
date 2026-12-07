#include "GetWeightSum_genjet.h"

void GetWeightSum_genjet::initializeAnalyzer(){
  /*
  fChain->SetBranchStatus("*",0);
  fChain->SetBranchStatus("IsData",1);
  UInt_t found = 0;
  fChain->SetBranchStatus("genjet*", 1, &found);
  cout << "Matched branches: " << found << endl;
  cout << fChain->GetBranchStatus("genjet_pt") << endl;
  if(!IsDATA){
    fChain->SetBranchStatus("gen_weight",1);
    if(fChain->GetBranch("weight_Scale")) fChain->SetBranchStatus("weight_Scale",1);
  }
  */
  JHAnalyzerBase::initializeAnalyzer();
}

void GetWeightSum_genjet::EventLoop(){
}
void GetWeightSum_genjet::TruthLoop(){

  double weight = 1.;
  double weight_sign = 1.;
  if(!IsDATA){
    weight = MCweight(false,false);
    weight_sign = MCweight(true,false);
  }

  AnalyzerCore::FillHist("sumW", 0, weight, 1, 0., 1.);
  AnalyzerCore::FillHist("sumSign", 0, weight_sign, 1, 0., 1.);
  if(!IsDATA && weight_Scale->size()>0){
    for(int i=0,n=weight_Scale->size();i<n;i++){
      AnalyzerCore::FillHist("sumW_Reweight", i, weight*weight_Scale->at(i), n, 0, n);
    }
  }
  /// 
  unsigned int ngenjet=genjet_pt->size();
  for(unsigned i = 0 ; i < ngenjet ; i++){
    int nBHadrons_b=genjet_nBHadrons_b->at(i);
    int nBHadrons_bbar=genjet_nBHadrons_bbar->at(i);
    AnalyzerCore::FillHist("nBHadrons_b__nBHadrons_bbar",nBHadrons_b,nBHadrons_bbar,
	     weight_sign,
	     10,0,10,
	     10,0,10);
  }//end genjet loop
  
}
