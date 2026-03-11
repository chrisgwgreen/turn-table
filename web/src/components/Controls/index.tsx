"use client";

import classname from "classname";
import { initializeApp } from "firebase/app";
import { getDatabase, onValue, ref, set } from "firebase/database";
import { useEffect, useState } from "react";
import { useToggleSlider } from "react-toggle-slider";
import styles from "./control.module.scss";

const firebaseConfig = {
  apiKey: process.env.NEXT_PUBLIC_API_KEY,
  authDomain: process.env.NEXT_PUBLIC_AUTH_DOMAIN,
  projectId: process.env.NEXT_PUBLIC_PROJECT_ID,
  databaseURL: process.env.NEXT_PUBLIC_DATABASE_URL,
  storageBucket: process.env.NEXT_PUBLIC_STORAGE_BUCKET,
  messagingSenderId: process.env.NEXT_PUBLIC_MESSAGE_SENDER_ID,
  appId: process.env.NEXT_PUBLIC_APP_ID,
};

const app = initializeApp(firebaseConfig);

const Controls = () => {
  const [direction, setDirection] = useState();
  const [isMe, setIsMe] = useState(false);

  const db = getDatabase(app);

  const [toggleSlider, active] = useToggleSlider({
    barBackgroundColorActive: "#DBBDFD",
  });

  const onLeftClick = () => {
    if (direction === 0) {
      set(ref(db, "direction"), active ? 1 : -1);
      setIsMe(true);
    }
  };

  const onRightClick = () => {
    if (direction === 0) {
      set(ref(db, "direction"), active ? -1 : 1);
      setIsMe(true);
    }
  };

  const onStopClick = () => {
    if (isMe) {
      set(ref(db, "direction"), 0);
      setIsMe(false);
    }
  };

  useEffect(() => {
    const starCountRef = ref(db, "direction");
    onValue(starCountRef, (snapshot) => {
      const data = snapshot.val();

      setDirection(data);
    });
  }, [db]);

  return (
    <>
      <div className={styles.headerWrapper}>
        <img
          src="/logo.svg"
          alt="Creature Comforts Logo"
          width={150}
          height={50}
        />
      </div>
      <div className={styles.toggleWrapper}>
        <img
          src="/rotate.svg"
          alt="Invert controls"
          width={20}
          height={20}
          onContextMenu={(e) => e.preventDefault()}
        />
        {toggleSlider}
      </div>
      <div className={styles.buttonWrapper}>
        <button
          onMouseUp={onStopClick}
          onMouseDown={onLeftClick}
          onTouchStart={onLeftClick}
          onTouchEnd={onStopClick}
          className={classname(styles.box, {
            [styles.active]: direction === (active ? 1 : -1),
          })}
          onContextMenu={(e) => e.preventDefault()}
        >
          <img
            src="/left.svg"
            alt="Left icon"
            width={100}
            height={20}
            onContextMenu={(e) => e.preventDefault()}
          />
        </button>
        <button
          onMouseUp={onStopClick}
          onMouseDown={onRightClick}
          onTouchStart={onRightClick}
          onTouchEnd={onStopClick}
          className={classname(styles.box, {
            [styles.active]: direction === (active ? -1 : 1),
          })}
          onContextMenu={(e) => e.preventDefault()}
        >
          <img
            src="/right.svg"
            alt="Right icon"
            width={100}
            height={20}
            onContextMenu={(e) => e.preventDefault()}
          />
        </button>
      </div>
    </>
  );
};

export default Controls;
