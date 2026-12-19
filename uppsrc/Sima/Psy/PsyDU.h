#ifndef _Sima_Psy_PsyDU_h_
#define _Sima_Psy_PsyDU_h_

#include <Sima/Psy/Psy.h>
#include <Sima/World/DecisionUnit.h>

// The psychoanalytic decision unit ("PA", docs 07 section 5): the v38 apparatus behind
// the BaseDecisionUnit interface. It sees only the SensorData of the sense phase.
//
// Mapping (design, docs 04 and 07):
//   body hunger -> I0.3 (F01), body stomach -> I0.5 (F12), vision -> I0.4 (F10).
//   F32 command "VERB NAME" (from F30) -> ActionCommands:
//     MOVE_TO X    turn and walk to the nearest X in sight; done when X is in reach
//     SEARCH_FOR X wander until X is in sight; done when it is
//     EAT X        EAT the X in reach; done when the body reports the EAT
//   Completion is reported to F30 by name (PsyContext::completedCommand).

namespace Sima {

class PsyDecisionUnit : public BaseDecisionUnit {
public:
	PsyDecisionUnit();

	// Loads the memory (JSON) and the personality parameters (properties; empty = defaults).
	bool Setup(const String& memoryFile, const String& parameterFile, String& error);

	String GetTypeKey() const override { return "PA"; }
	void Process(const SensorData& sd, Vector<ActionCommand>& out) override;

	Processor& GetProcessor() { return du; }
	const PsyContext& GetContext() const { return du.ctx; }

private:
	// Completion of the head command is decided from the sensors before the cycle runs
	// (F30 reads completedCommand during the cycle).
	bool Completed(const String& head, const SensorData& sd) const;

	Processor du;
	SimRandom rng;
	bool ready = false;
	String lastHead;                 // head command given in the previous step
};

}

#endif
