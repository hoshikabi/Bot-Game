#include "SoundManager.h"
#include"DxLib.h"

void SoundManager::Init() {
	/*m_bgmHandle[BgmId::Title] = LoadSoundMem("");*/
	m_bgmHandle[BgmId::Game] = LoadSoundMem("BGM/Stage1.wav");
	
	/*m_seHandle[] = LoadSoundMem("");
	m_seHandle[] = LoadSoundMem("");*/

	SetBgmVolume(m_bgmVolume);
	/*SetSeVolume(m_seVolume);*/
}

void SoundManager::Finalize() {
	StopBgm();
	for (auto& pair : m_bgmHandle) {
		DeleteSoundMem(pair.second);
	}
	/*for (auto& pair : m_seHandle) {
		DeleteSoundMem(pair.second);
	}*/

	m_bgmHandle.clear();
	/*m_seHandle.clear();*/
}

void SoundManager::PlayBgm(BgmId id) {
	//同じBGMが再生中なら何もしない
	if (m_currentBgm == id && CheckSoundMem(m_bgmHandle[id]) == 1) {
		return;
	}
	StopBgm();

	auto it = m_bgmHandle.find(id);
	if (it != m_bgmHandle.end() && it->second != -1) {
		PlaySoundMem(it->second, DX_PLAYTYPE_LOOP);
		m_currentBgm = id;
	}
}

void SoundManager::StopBgm() {
	if (m_currentBgm != BgmId::None) {
		auto it = m_bgmHandle.find(m_currentBgm);
		if (it != m_bgmHandle.end() && it->second != -1) {
			StopSoundMem(it->second);
		}
		m_currentBgm = BgmId::None;
	}
}

void SoundManager::SetBgmVolume(int volume) {
	m_bgmVolume = volume;
	for (auto& pair : m_bgmHandle) {
		if (pair.second != -1) {
			ChangeVolumeSoundMem(m_bgmVolume, pair.second);
		}
	}
}

void SoundManager::PlaySe(SeId id) {
	auto it = m_seHandle.find(id);
	if (it != m_seHandle.end() && it->second != -1) {
		//バックグランドで単発再生
		PlaySoundMem(it->second, DX_PLAYTYPE_BACK);
	}
		
}

void SoundManager::SetSeVolume(int volume) {
	m_seVolume = volume;
	for (auto& pair : m_seHandle) {
		if (pair.second != -1) {
			ChangeVolumeSoundMem(m_seVolume, pair.second);
		}
	}
}
