// padthv1_config.h
//
/****************************************************************************
   Copyright (C) 2012-2026, rncbc aka Rui Nuno Capela. All rights reserved.

   This program is free software; you can redistribute it and/or
   modify it under the terms of the GNU General Public License
   as published by the Free Software Foundation; either version 2
   of the License, or (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License along
   with this program; if not, write to the Free Software Foundation, Inc.,
   51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.

*****************************************************************************/

#ifndef __padthv1_config_h
#define __padthv1_config_h

#include "config.h"

#include "padthv1_presets.h"

#include <QSettings>
#include <QStringList>
#include <QList>

// forward decls.
class padthv1_programs;
class padthv1_controls;

class QDir;


//-------------------------------------------------------------------------
// padthv1_eq_band - parametric EQ band settings.
// Band types are fixed by position: low=LoShelf, mid=Peak, high=HiShelf.
//

struct padthv1_eq_band
{
	float freq;  // Hz          — band center/shelf frequency
	float q;     // Q factor    — bandwidth / resonance
	float gain;  // dB  -70..+6 — band gain (0 = unity/flat)
};


//-------------------------------------------------------------------------
// padthv1_eq_preset - Named EQ preset slot (index 2+).
//

struct padthv1_eq_preset
{
	QString name;         // user-visible label for the preset slot

	float attack;         // compressor atack time (millseconds)
	float release;        // compressor release time (ms)

	padthv1_eq_band low;  // Peak (low-band EQ)
	padthv1_eq_band mid;  // LoShelf (mid-band EQ)
	padthv1_eq_band high; // HiShelf (high-band EQ)
};


//-------------------------------------------------------------------------
// padthv1_config - Prototype settings class (singleton).
//

class padthv1_config : public QSettings
{
public:

	// Constructor.
	padthv1_config();

	// Default destructor.
	~padthv1_config();

	// Default options...
	QString sPreset;
	QString sPresetDir;
	QString sSampleDir;

	// Knob behavior modes.
	int iKnobDialMode;
	int iKnobEditMode;

	// Default randomize factor (percent).
	float fRandomizePercent;

	// Special persistent options.
	bool bControlsEnabled;
	bool bProgramsEnabled;
	bool bProgramsPreview;
	bool bPresetsPreview;
	bool bUseNativeDialogs;
	// Run-time special non-persistent options.
	bool bDontUseNativeDialogs;

	// Custom color palette/widget style themes.
	QString sCustomColorTheme;
	QString sCustomStyleTheme;

	// Micro-tuning options.
	bool    bTuningEnabled;
	float   fTuningRefPitch;
	int     iTuningRefNote;
	QString sTuningScaleDir;
	QString sTuningScaleFile;
	QString sTuningKeyMapDir;
	QString sTuningKeyMapFile;

	// Presets database.
	padthv1_presets presets;

	// Singleton instance accessor.
	static padthv1_config *getInstance();

	// Preset utility methods.
	QString presetFile(const QString& sPreset);
	void setPresetFile(const QString& sPreset, const QString& sPresetFile);
	void removePreset(const QString& sPreset);

	// Presets utility methods.
	void loadPresets();
	void savePresets();

	static void importPresets(
		const QString& sFilename,
		padthv1_presets *pPresets);
	static void exportPresets(
		const QString& sFilename,
		padthv1_presets *pPresets);

	// Programs utility methods.
	void loadPrograms(padthv1_programs *pPrograms);
	void savePrograms(padthv1_programs *pPrograms);

	// Controllers utility methods.
	void loadControls(padthv1_controls *pControls);
	void saveControls(padthv1_controls *pControls);

	// DYN1_COMPRESS value used by default for new voices
	// (index 0=Off, 1=Legacy, 2+=custom slot)
	int iDefaultEQPreset;

	QList<padthv1_eq_preset> eq_presets;

	void loadEQPresets();
	void saveEQPresets();

protected:

	// Absolute/relative path functors.
	struct MapPath
	{
		virtual QString operator()(const QString& sPath) const
			{ return sPath; }
	};

	static void loadPresets(
		QSettings *pSettings,
		padthv1_presets *pPresets,
		const MapPath& mapPath = MapPath());
	static void savePresets(
		QSettings *pSettings,
		padthv1_presets *pPresets,
		const MapPath& mapPath = MapPath());

	static int loadPresetsConf(
		QSettings *pSettings,
		padthv1_presets *pPresets);
	static int loadPresetsConfDir(
		padthv1_presets *pPresets,
		const QDir& dir, QStringList& confs);

	void clearPrograms();
	void clearControls();

	// Explicit I/O methods.
	void load();
	void save();

private:

	// The singleton instance.
	static padthv1_config *g_pSettings;
};


#endif	// __padthv1_config_h

// end of padthv1_config.h
