
#pragma once

/*

	TODO:

	- center labels. useful when big names and centered widget

*/

#include "ofMain.h"

#define IMGUI_DEFINE_MATH_OPERATORS // Access to math operators
#include "imgui_internal.h"
#include "ofxImGui.h"

#include "SurfingGuiConstants.h"

// All the magic is here!
// Code from
// https://github.com/altschuler/imgui-knobs
#include "imgui-knobs.h"

using namespace ImGui;

//#define SPEED_RATIO 250

//--

namespace ofxImGuiSurfing
{
	// Maps SurfingGuiTypes knob enum to ImGuiKnobVariant.
	// Returns -1 if the type is not a knob type.
	namespace detail
	{
		inline int getKnobVariant(SurfingGuiTypes type)
		{
			switch (type)
			{
			case OFX_IM_KNOB_TICKKNOB:      return ImGuiKnobVariant_Tick;
			case OFX_IM_KNOB_DOTKNOB:       return ImGuiKnobVariant_Dot;
			case OFX_IM_KNOB_WIPERKNOB:     return ImGuiKnobVariant_Wiper;
			case OFX_IM_KNOB_WIPERONLYKNOB: return ImGuiKnobVariant_WiperOnly;
			case OFX_IM_KNOB_WIPERDOTKNOB:  return ImGuiKnobVariant_WiperDot;
			case OFX_IM_KNOB_STEPPEDKNOB:   return ImGuiKnobVariant_Stepped;
			case OFX_IM_KNOB_SPACEKNOB:     return ImGuiKnobVariant_Space;
			default: return -1;
			}
		}
	}

	//--------------------------------------------------------------
	template<typename ParameterType>
	inline bool AddKnobStyled(ofParameter<ParameterType>& p, SurfingGuiTypes type = OFX_IM_KNOB_TICKKNOB, float size = 0, string format = "-1", SurfingGuiFlags flags = 0, float speed = 0, int steps = -1)
	{
		ImGuiKnobFlags _flags = 0;

		// Activate the enabled flags
		if (flags & SurfingGuiFlags_NoInput) _flags += ImGuiKnobFlags_NoInput;
		if (flags & SurfingGuiFlags_NoTitle) _flags += ImGuiKnobFlags_NoTitle;
		if (flags & SurfingGuiFlags_TooltipValue) _flags += ImGuiKnobFlags_ValueTooltip;
		if (flags & SurfingGuiFlags_DragHorizontal) _flags += ImGuiKnobFlags_DragHorizontal;

		auto tmpRef = p.get();
		string n = p.getName();
		const auto& info = typeid(ParameterType);

		bool b = false;
		bool bUnknown = false;

		//--

		// Resolve default format

		if (info == typeid(float))
		{
			if (format == "-1") format = "%.1f";
		}
		else if (info == typeid(int))
		{
			if (format == "-1") format = "%i";
		}

		// Unknown Types

		else
		{
			bUnknown = true;
			ofLogWarning("ofxSurfingImGui") << "Could not add a Styled Knob control to element " << p.getName() << " bc this type!";

			return false;
		}

		//--

		//// Fix speed bug
		//if (speed == -1)
		//{
		//	speed = (abs)(p.getMax() - p.getMin()) / (float)SPEED_RATIO;
		//}

		//--

		// Dispatch to the correct knob variant using lookup table

		int variant = detail::getKnobVariant(type);
		if (variant != -1)
		{
			if constexpr (std::is_same_v<ParameterType, float>)
			{
				b = ImGuiKnobs::Knob(n.c_str(), (float*)&tmpRef, p.getMin(), p.getMax(),
					speed, format.c_str(), (ImGuiKnobVariant_)variant, size, _flags, steps);
			}
			else if constexpr (std::is_same_v<ParameterType, int>)
			{
				b = ImGuiKnobs::KnobInt(n.c_str(), (int*)&tmpRef, p.getMin(), p.getMax(),
					speed, format.c_str(), (ImGuiKnobVariant_)variant, size, _flags);
			}
		}

		//--

		if (b)
		{
			p.set(tmpRef);
			return true;
		}

		return false;
	}
}
