#pragma once
#include<unordered_map>
#include<string>

enum class BgmId
{
	Title,
	Game,
	None
};

enum class SeId
{
	Shot,
	bound
};
class SoundManager
{
public:
	static SoundManager& GetInstance() {
		static SoundManager instance;
		return instance;
	}

	//‰Šú‰»
	void Init();
	void Finalize();

	//BGM§Œä
	void PlayBgm(BgmId id);
	void StopBgm();
	void SetBgmVolume(int volume);//0`255

	//SE§Œä
	void PlaySe(SeId id);
	void SetSeVolume(int volume);//0~255

private:
	SoundManager() = default;
	~SoundManager() = default;
	SoundManager(const SoundManager&) = delete;
	SoundManager& operator = (const SoundManager&) = delete;

	std::unordered_map<BgmId, int>m_bgmHandle;
	std::unordered_map<SeId, int>m_seHandle;

	BgmId m_currentBgm = BgmId::None;
	int m_bgmVolume = 180;
	int m_seVolume = 200;
};

