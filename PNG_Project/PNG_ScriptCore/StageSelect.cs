using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class StageSelect : entityType
    {
        void onCreate()
        {
            PlayCustomBGAnimation();
        }

        void onUpdate(double dt)
        {

        }

        private async void PlayCustomBGAnimation()
        {
            for (int i = 1; i <= 6; i++)
            {
                SwitchBGTexture(i);
                await Task.Delay(100); // 0.1 seconds
            }

            for (int i = 6; i >= 1; i--)
            {
                SwitchBGTexture(i);
                await Task.Delay(100); // 0.1 seconds
            }

            // Recursive loop
            PlayCustomBGAnimation();
        }

        private void SwitchBGTexture(int texIndex)
        {
            textureComponentType tileTex = getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = $"Stage_Select_BG_{texIndex.ToString()}";
            tileTex.texture = newTex;
        }
    }
}
