###
import os
import glob
def MakeCommand(_from,_to):
    ret='rm '+_to+";"+'mkdir -p '+_to+";rmdir "+_to+";"
    ret+='ln -sT '+_from+" "+_to ## -T option for direct link

    return ret
def MakeLink(_from,_to):
    #_from='/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2016preVFP/DYJetsToMuMu_M-50_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261204_152510'
    #_to='/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2016preVFP/MC/DYJetsToMuMu_M-50_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261204_152510'
    
    command=MakeCommand(_from,_to)
    print(command)
    os.system(command)
def MakeTXT(year,samplename,_to):
    #2018/Sample/ForKNU
    print(_to+"/*.root")
    rootlist=glob.glob(_to+"/*/*.root")
    print('len(rootlist)=',len(rootlist))
    f=open(year+"/Sample/ForKNU/"+samplename+".txt",'w')
    for r in rootlist:
        f.write(r+"\n")
    f.close()
    
dict_dirs={
    '2016preVFP_tt':{
        'from':'/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2016preVFP/DYJetsToTauTau_M-50_AtLeastOneEorMuDecay_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261207_102007',
        'to':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2016preVFP/MC/DYJetsToTauTau_M-50_AtLeastOneEorMuDecay_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261207_102007',
        'name':'DYJetsToTauTau_MiNNLO'
    },
    
    '2016postVFP_tt':{
        'from':'/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2016postVFP/DYJetsToTauTau_M-50_AtLeastOneEorMuDecay_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261207_102230',
        'to':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2016postVFP/MC/DYJetsToTauTau_M-50_AtLeastOneEorMuDecay_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261207_102230',
        'name':'DYJetsToTauTau_MiNNLO'
    },

    
    '2017_tt':{
        'from':'/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2017/DYJetsToTauTau_M-50_AtLeastOneEorMuDecay_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261207_102445',
        'to':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2017/MC/DYJetsToTauTau_M-50_AtLeastOneEorMuDecay_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261207_102445',
        'name':'DYJetsToTauTau_MiNNLO'
    },
    
    '2018_tt':{
        'from':'/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2018/DYJetsToTauTau_M-50_AtLeastOneEorMuDecay_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261207_102822',
        'to':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2018/MC/DYJetsToTauTau_M-50_AtLeastOneEorMuDecay_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261207_102822',
        'name':'DYJetsToTauTau_MiNNLO'
    },
        
    
}
for info in dict_dirs:
    print('---',info,'---')
    _from=dict_dirs[info]['from']
    _to=dict_dirs[info]['to']
    print(_from)
    print(_to)
    ##def MakeLink(_from,_to):
    MakeLink(_from,_to)
    #def MakeTXT(year,samplename,_to):
    year=info.split('_')[0]
    samplename=dict_dirs[info]['name']
    MakeTXT(year,samplename,_to)
