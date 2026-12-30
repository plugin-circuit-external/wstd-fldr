/** Copyright (c) Wasted Audio 2023 - GPL-3.0-or-later */

#ifndef _HEAVY_LV2_WSTD_FLDR_
#define _HEAVY_LV2_WSTD_FLDR_

#include <atomic>
#include "DistrhoPlugin.hpp"
#include "DistrhoPluginInfo.h"
#include "Heavy_WSTD_FLDR.hpp"

START_NAMESPACE_DISTRHO

static void hvSendHookFunc(HeavyContextInterface *c, const char *sendName, uint32_t sendHash, const HvMessage *m);
static void hvPrintHookFunc(HeavyContextInterface *c, const char *printLabel, const char *msgString, const HvMessage *m);

class HeavyDPF_WSTD_FLDR : public Plugin
{
public:
  enum Parameters
  {
    paramFldr,
    paramLmtr,
    paramMix,
    
    
  };



  HeavyDPF_WSTD_FLDR();
  ~HeavyDPF_WSTD_FLDR() override;

  void handleMidiInput(uint32_t frames, const MidiEvent* midiEvents, uint32_t midiEventCount);
  void handleMidiSend(uint32_t sendHash, const HvMessage *m);
  void hostTransportEvents(uint32_t frames);
  void setOutputParameter(uint32_t sendHash, const HvMessage *m);

protected:
  // -------------------------------------------------------------------
  // Information

  const char* getLabel() const noexcept override
  {
    return "WSTD_FLDR";
  }

  const char* getMaker() const noexcept override
  {
    return "Wasted Audio";

  }
  const char* getHomePage() const override
  {
    return "https://wasted.audio/software/wstd_fldr";
  }

  const char* getLicense() const noexcept override
  {
    return "GPL-3.0-or-later";

  }

  uint32_t getVersion() const noexcept override
  {
    return d_version(1, 1, 1);

  }

  int64_t getUniqueId() const noexcept override
  {
    return int64_t( 0x9CF7CEBA );
  }

  // -------------------------------------------------------------------
  // Init

  void initParameter(uint32_t index, Parameter& parameter) override;
  

  // -------------------------------------------------------------------
  // Internal data

  float getParameterValue(uint32_t index) const override;
  void  setParameterValue(uint32_t index, float value) override;

  // -------------------------------------------------------------------
  // Process

  void activate() override;
  // void deactivate() override;

#if DISTRHO_PLUGIN_WANT_MIDI_INPUT
  void run(const float** inputs, float** outputs, uint32_t frames, const MidiEvent* midiEvents, uint32_t midiEventCount) override;
#else
  void run(const float** inputs, float** outputs, uint32_t frames) override;
#endif

  // -------------------------------------------------------------------
  // Callbacks

  void sampleRateChanged(double newSampleRate) override;

  // -------------------------------------------------------------------

private:
  // parameters
  std::atomic<float> _parameters[3]; // set on any thread
  std::atomic<bool> _changed[3] {}; // not yet passed on to the engine
  bool _hasRun = false;
  void sendParameter(uint32_t index);

  // transport values
  bool wasPlaying = false;
  double nextClockTick = 0.0;
  double sampleAtCycleStart = 0.0;

  // midi out buffer
  int midiOutCount;
  MidiEvent midiOutEvent;

  // heavy context
  HeavyContextInterface *_context;

  // HeavyDPF_WSTD_FLDR<float> fWSTD_FLDR;

  DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HeavyDPF_WSTD_FLDR)
};

// -----------------------------------------------------------------------

END_NAMESPACE_DISTRHO

#endif // _HEAVY_LV2_WSTD_FLDR_
