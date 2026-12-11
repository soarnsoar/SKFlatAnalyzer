#TTsemiLepChargeScoreEfficiencyMeasurement
mkdir -p logs/
SKIM="--skim SkimTree_SingleLepton_1DeepJetTightWP"

FLAG="--userflags use_beff_dasym,JETPUID_L,newlepveto,chi2kincut,bdt2608.2,splitcharge,jcorrelstudy"

#YEAR=2018
MAXJOB=" --nmax 800 "



MEM_TT="--memory 9600" ##weight=3 -> 120
C_TT="--count 4"
MEM_DY="--memory 9600" ## weight=2 -> 20
C_DY="--count 4"
MEM_tW="--memory 9600"
C_tW="--count 4"
MEM_ST="--memory 9600"
C_ST="--count 4"



NJOB=200


ARR_YEAR=(2016preVFP 2016postVFP 2017 2018)
#ARR_YEAR=(2018)
for YEAR in ${ARR_YEAR[@]};do
    SKFlat.py -a TTsemiLepChargeScoreEfficiencyMeasurement  ${SKIM} -i TTLJ_powheg -n ${NJOB} -e ${YEAR} $FLAG ${MAXJOB} ${MEM_TT} ${C_TT} &> logs/${YEAR}_TTLJ.log&
    SKFlat.py -a TTsemiLepChargeScoreEfficiencyMeasurement  ${SKIM} -i TTLL_powheg -n ${NJOB} -e ${YEAR} $FLAG ${MAXJOB} ${MEM_TT} ${C_TT} &> logs/${YEAR}_TTLL.log&
done
