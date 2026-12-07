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
    '2016preVFP_mm':{
        'from':'/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2016preVFP/DYJetsToMuMu_M-50_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261204_152510',
        'to':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2016preVFP/MC/DYJetsToMuMu_M-50_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261204_152510',
        'name':'DYJetsToMuMu_MiNNLO'
    },
    '2016preVFP_ee':{
        'from':'/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2016preVFP/DYJetsToEE_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261204_152443',
        'to':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2016preVFP/MC/DYJetsToEE_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261204_152443',
        'name':'DYJetsToEE_MiNNLO'        
    },
    
    '2016postVFP_mm':{
        'from':'/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2016postVFP/DYJetsToMuMu_M-50_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261204_152945',
        'to':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2016postVFP/MC/DYJetsToMuMu_M-50_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261204_152945',
        'name':'DYJetsToMuMu_MiNNLO'
    },
    '2016postVFP_ee':{
        'from':'/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2016postVFP/DYJetsToEE_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261204_152918',
        'to':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2016postVFP/MC/DYJetsToEE_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261204_152918',
        'name':'DYJetsToEE_MiNNLO'
    },
    
    '2017_mm':{
        'from':'/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2017/DYJetsToMuMu_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261204_152334',
        'to':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2017/MC/DYJetsToMuMu_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261204_152334',        
        'name':'DYJetsToMuMu_MiNNLO'
    },
    '2017_ee':{
        'from':'/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2017/DYJetsToEE_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261204_152307',
        'to':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2017/MC/DYJetsToEE_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261204_152307',
        'name':'DYJetsToEE_MiNNLO'
    },
    
    '2018_mm':{
        'from':'/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2018/DYJetsToMuMu_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261204_152109',
        'to':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2018/MC/DYJetsToMuMu_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261204_152109',
        'name':'DYJetsToMuMu_MiNNLO'
    },
    '2018_ee':{
        'from':'/pnfs/knu.ac.kr/data/cms/store/user/hyseo/SKFlat/2018/DYJetsToEE_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/SKFlat_Run2UltraLegacy_v3/261204_152025',
        'to':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2018/MC/DYJetsToEE_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/261204_152025',
        'name':'DYJetsToEE_MiNNLO'
    }
        
    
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
