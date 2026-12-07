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
  double weight_sign = MCweight(true,false);


  double etacut=2.4;
  double ptcut=30;

  unsigned int n_b_genjet=0;
  unsigned int n_bbar_genjet=0;

  unsigned int ngenjet=genjet_pt->size();
  for(unsigned i = 0 ; i < ngenjet ; i++){
    double this_pt=genjet_pt->at(i);
    double this_aeta=fabs(genjet_eta->at(i));
    if(this_pt<ptcut)continue;
    if(this_aeta>etacut)continue;


    int nBHadrons_b=genjet_nBHadrons_b->at(i);
    int nBHadrons_bbar=genjet_nBHadrons_bbar->at(i);

    if(nBHadrons_b==1 && nBHadrons_bbar==0) n_b_genjet+=1;
    if(nBHadrons_b==0 && nBHadrons_bbar==1) n_bbar_genjet+=1;
  }
  AnalyzerCore::FillHist("n_b_genjet__n_bbar_genjet",n_b_genjet,n_bbar_genjet,
			 weight_sign,
			 30,0,30,
			 30,0,30);


  AnalyzerCore::FillHist("n_b_genjet__n_bbar_genjet__apply_r_bPDFsym",n_b_genjet,n_bbar_genjet,
			 weight_sign*r_bPDFsym,
			 30,0,30,
			 30,0,30);

  //r_bPDFsym

  AnalyzerCore::FillHist("n_b_genjet__n_bbar_genjet__nom_weight",n_b_genjet,n_bbar_genjet,
			 weight,
			 30,0,30,
			 30,0,30);

  
}
