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
  v_b_genjet.SetPxPyPzE(0,0,0,0);
  double weight_sign = MCweight(true,false);
  TLorentzVector this_vZ;
  this_vZ=gen_l0_dressed+gen_l1_dressed;
  double this_mZ=this_vZ.M();
  if(this_mZ < 60. || this_mZ>120.) return;
  //---lepton pt/eta---//
  double pt_l0=gen_l0_dressed.Pt();
  double pt_l1=gen_l1_dressed.Pt();
  double leading_pt = max(pt_l0,pt_l1);
  double subleading_pt = min(pt_l0,pt_l1);
  if(leading_pt < 25.) return;
  if(subleading_pt < 15.) return;
  if(fabs(gen_l0_dressed.Eta())>2.4) return;
  if(fabs(gen_l1_dressed.Eta())>2.4) return;


  double etacut=2.4;
  double ptcut=30;

  unsigned int n_b_genjet=0;
  unsigned int n_bbar_genjet=0;

  unsigned int ngenjet=genjet_pt->size();


  int idx_b_genjet=-1;

  for(unsigned i = 0 ; i < ngenjet ; i++){
    double this_pt=genjet_pt->at(i);
    double this_aeta=fabs(genjet_eta->at(i));
    if(this_pt<ptcut)continue;
    if(this_aeta>etacut)continue;


    int nBHadrons_b=genjet_nBHadrons_b->at(i);
    int nBHadrons_bbar=genjet_nBHadrons_bbar->at(i);

    if(nBHadrons_b==1 && nBHadrons_bbar==0){
      n_b_genjet+=1;
      idx_b_genjet=i;
    }
    if(nBHadrons_b==0 && nBHadrons_bbar==1){
      n_bbar_genjet+=1;
      idx_b_genjet=i;
    }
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

  //rapidity bin
  //TString JHAnalyzerBase::Get_rapidity_region_suffix(TLorentzVector this_Z, TLorentzVector this_b){
  if(n_b_genjet==1 && n_bbar_genjet==0){//Z+b
    v_b_genjet.SetPtEtaPhiE(genjet_pt->at(idx_b_genjet), genjet_eta->at(idx_b_genjet), genjet_phi->at(idx_b_genjet), genjet_energy->at(idx_b_genjet));
    TString rapiditybin_suffix=Get_rapidity_region_suffix(this_vZ,v_b_genjet);
    AnalyzerCore::FillHist("Z_b_"+rapiditybin_suffix,0.5,weight_sign,1,0,1);
    AnalyzerCore::FillHist("Z_b_"+rapiditybin_suffix+"__apply_r_bPDFsym",0.5,weight_sign*r_bPDFsym,1,0,1);
    AnalyzerCore::FillHist("Z_b_"+rapiditybin_suffix+"__nom_weight",0.5,weight,1,0,1);
    
  }else if(n_b_genjet==0 && n_bbar_genjet==1){//Z+bbar
    v_b_genjet.SetPtEtaPhiE(genjet_pt->at(idx_b_genjet), genjet_eta->at(idx_b_genjet), genjet_phi->at(idx_b_genjet), genjet_energy->at(idx_b_genjet));
    TString rapiditybin_suffix=Get_rapidity_region_suffix(this_vZ,v_b_genjet);
    AnalyzerCore::FillHist("Z_bbar_"+rapiditybin_suffix,0.5,weight_sign,1,0,1);
    AnalyzerCore::FillHist("Z_bbar_"+rapiditybin_suffix+"__apply_r_bPDFsym",0.5,weight_sign*r_bPDFsym,1,0,1);
    AnalyzerCore::FillHist("Z_bbar_"+rapiditybin_suffix+"__nom_weight",0.5,weight,1,0,1);
    
  }
  

  
}
